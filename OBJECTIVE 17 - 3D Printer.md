# OBJECTIVE 17 - 3D Printer #
| | |
|---|---|
| **Difficulty** | ❄️❄️❄️ |
| **Category** | IoT / Web — multi-stage credential chain |
| **Tools** | Browser, `strings`, Wireshark, G-code viewer |
| **Weakness (CWE)** | [CWE-306 — Missing Authentication](https://cwe.mitre.org/data/definitions/306.html) (chain — see report finding [**NP-17**](PENTEST-REPORT.md#np-17)) |
[Direct Link](https://printer.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Help Piney Sappington in the Subterranean Chamber stop a print farm that won't stop printing. Its admin panel is locked behind two-factor, and the emergency stop is behind that.

#

## HINTS: ##
<details>
  <summary>Hints provided for Objective 17</summary>
  
>-  A hidden device might have its own camera feed, and whatever passes over its wires can be captured. Between what you see and what you capture, a credential is bound to show up.
>-  The firmware behind a device often names APIs the dashboard never shows you. Pull it apart and read what it says about itself.


</details>

#  

## Attack chain at a glance
 
```mermaid
flowchart TD
    A[Public dashboard] --> B[Download firmware from Changelog]
    B --> C["strings → hidden /api endpoints"]
    C --> D["/api/devicelist → hidden 'Maintenance' device"]
    D --> E["/static/Maintenance.mp4 camera feed → maintenance login"]
    E --> F[Maintenance Center → download USB capture]
    F --> G[Decode HID keystrokes → admin credentials]
    F --> H[Reassemble G-code → read printed 2FA token 7694-3018]
    G --> I[Admin login]
    H --> I
    I --> J[Pass 2FA → EMERGENCY STOP]
```

#

## PROCEDURE : ##

For this challenge we are pointed towards a 'HomeForge' 3D-Printer management portal.  The home page has links to three other pages: **Changelog**, **Maintenance** and **Admin**.  The admin and maintenance portals are both password protected - so we'll put those aside for now.  

The Home page includes link to 'live feeds' of the 3D-Printers going about their job - although they appear to all be static MP4 files on a loop.  The Home page also shows us that there are four printers named `Printer1`, `Printer2`, `Printer3` and `Printer4` running Firmware Version 1.2.4 and one printer named `MFA` that is on an older firmware version; 1.2.2 which also happens to be in a _Stalled_ status.

Interestingly, if you try to watch the 'live feed' for the `MFA` printer the dashboard throws an error citing _"Hidden for security reasons - Security policy SEC-448 prevents remote monitoring_.

Looking at the **Changelog** page it lists three firmware versions, each with a download link, but the only link that works is the one for [firmware_arm.1.2.4.bin](Assets/firmware_arm.1.2.4.bin).  If we run `strings` on this firmware file two things stand out right away.  Somewhere near the top of the `strings` output there's a list of API endpoints:

```bash
└─$ strings firmware_arm.1.2.4.bin | grep api
/api/devicelist
/api/pause
/api/abort
/api/print
/api/feed
/api/status
```

and almost towards the very end of the list we can see some interesting IPs and a string that looks suspiciously like a password:

```bash
glibc.rtld.optional_static_tls
Printer-A
192.168.1.10
Printer-B
192.168.1.11
OrbitalWorkshopWiFi
SuperSecret123
v1.4.2
CAk[S
GCC: (Debian 14.2.0-19) 14.2.0
```

The dashboard only ever uses `/api/status`, `/api/info` and `/api/feed`. 

The firmware reveals three control endpoints the UI never shows: `/api/abort`, `/api/pause`, `/api/print` and `/api/devicelist`. 

The API pattern is `/api/<endpoint>/<device>`.  Let's start by exploring the `/api/devicelist` API endpoint by pointing our browser towards `https://printer.2026.holidayhackchallenge.com/api/devicelist`.  The API returns the following JSON:

```json
{
  "devices": [
    "Printer1",
    "Printer2",
    "Printer3",
    "Printer4",
    "MFA",
    "Maintenance"
  ]
}
```

That's interesting - there appears to be a sixth device named `Maintenance` that is not exposed on the dashboard.  Since the functioning printers' live feeds are all accessible at `/static/<DeviceName>.mp4`, let's see if the same exists for the `Maintenance` device at `https://printer.2026.holidayhackchallenge.com/static/Maintenance.mp4`.  

Bingo!  That points to a camera feed showing an elf holding a sticky-note with a username and password, presumably for the maintenance portal:

<img width="891" height="683" alt="image" src="https://github.com/user-attachments/assets/d041e3bc-cc01-4aa1-8b12-38b7f64f84ba" />


Now if we log in to the maintenance portal with these newly-discovered credentials, we have access to Power ON/OFF the printers and to download a _USB Diagnostic Capture_ for each one.  Nevertheless, the only USB Diagnostic link that works is the one for the `MFA` printer - so that' most probably where we should look next.  

Clicking the link downloads a [MFA.zip](Assets/MFA.zip) file which contains a `MFA.pcapng` capture file that we can open and explore using [WireShark](https://www.wireshark.org/).  This is where things start to get really interesting.

First thing after opening the .pcap file, going to **Statistics > Capture File Properties** we can see that the **Link type** is identified as _USB packets with Linux header and padding_.  So the .pcap file appears to be a capture of USB traffic.  By selecting **Statistics > Conversations** we can see that there appear to be 6 USB devices (`2.2.0`, `2.2.1`, `2.2.10`, `2.2.2`, `2.2.5` and `2.2.6`) communicating with the host.  These "addresses" are in the format `<bus>.<device>.<endpoint>`, so for example, `2.2.1` means bus 2, device 2, endpoint 1.  `host` refers to the computer that these devices are connected to.  An "endpoint" is sort of a port assigned to a device function, so a keyboard, mouse and webcam all get their unique endpoint numbers and a combo-device (eg. webcam with built-in microphone) would get two or more endpoint numbers.  The captured packets all include a `URB transfer type` flag which can help us determine the _type_ of traffic being transmitted in that packet.  An **Interrupt** refers to small, frequent messages (eg. from mice and keyboards) while **Bulk** refers to larger data transfers such as to/from external storage devices, printers, etc..  Now comes the tricky part - we need to try to identify which USB might be a keyboard and see if we can get some useful keypress data from the capture.

A quick Google search suggests that we should filter for `usb.transfer_type == 0x01`.  This whittles down our possible devices of interested to three: `2.2.1`, `2.2.5` and `2.2.10`.  From the same Google search we also learn that keyboard interrupts are **Interrupt** type and have `usb.capdata` value that is 8-bytes long.  Byte `0` indicates a modifier key such as `<Shift>`, byte 1 is reserved and bytes 2 to 7 hold the information of which key was pressed.  When a key is released an all-zero packet is generated.  So if any of our three devices frequently transmits `usb.capdata == 00:00:00:00:00:00:00:00` it's probably our keyboard.  Sure enough, if we apply that filter we can see that the only device that transmits those kinds of packets is `2.2.1`.  To make things a bit easier to follow, we cna now add a column to our WireShark view that displays the contents of `usb.capdata` and we can apply the filter `usb.src==2.2.1 and usb.capdata` to filter only for packets originating from the keyboard which contain keypress information.

<img width="1225" height="349" alt="image" src="https://github.com/user-attachments/assets/e88709a7-3624-4be7-8370-83f8c23bc7a7" />

As expected, we can see an all-zero packet alternating between each value of `usb.capdata` corresponding to the key being released after each press.  We can filter these out to by using: `usb.src==2.2.1 and usb.capdata and usb.capdata != 00:00:00:00:00:00:00:00` which leaves us with just the data collected from 30 key-strokes.  Now to decode the individual key-strokes.  We already know from our previous research, that we should be looking at byte no.2 of each `usb.capdata` field, however these ar enot regular ASCII hex codes, instead they are **HID Usage IDs**.  I found the following Github page which helped me to decode the key-strokes: [https://github.com/tmk/tmk_keyboard/wiki/USB:-HID-Usage-Table](https://github.com/tmk/tmk_keyboard/wiki/USB:-HID-Usage-Table).

| Byte 2 Value | HID Usage ID |
| :----------: | :----------: |
| 13 | p |
| 15 | r |
| 0c | i |
| 11 | n |
| 17 | t | 
| 04 | a | 
| 07 | d | 
| 11 | n | 
| 0c | i | 
| 11 | n | 
| 2a | `BACKSPACE` | 
| 10 | m | 
| 2b | `TAB` | 
| 13 | p | 
| 22 | 5 | 
| 21 | 4 | 
| 16 | s | 
| 04 | a | 
| 1f | 2 | 
| 10 | m | 
| 19 | v | 
| 0b | h | 
| 0f | l | 
| 14 | q | 
| 0a | g | 
| 0e | k | 
| 1b | x | 
| 0d | j | 
| 1e | 1 | 
| 28 | `ENTER` | 

That is so awesome!  We can  see that somebody typed in `p r i n t a d n i n  <BKSP>  m  <TAB>  p 5 4 s a 2 m v h l q g k x j 1  <ENTER>`  So now we have a **username:** `printadmin` and a corresponding **password:** `p54sa2mvhlqgkxj1`.  But - our joy at finding the password is short-lived.  If we try accessing the HomeForge admin portal with those credentials we get asked for a MFA code.  This tells us that we probably have the correct credentials, but we need to figure out a way of getting the MFA code now.

<img width="445" height="259" alt="image" src="https://github.com/user-attachments/assets/687c231c-da71-458e-9c2a-a9b153614f34" />

The MFA prompt tells us to _Enter the code from the printed hardware token_ and seeing as we know there is a 3D printer named `MFA`, it looks like that printer is physically printing out the MFA tokens used to log in to the admin portal.  If the `MFA` printer is connected to the same host as the one in our capture file, perhaps we can find the value of the printed token somehow.  Let's try filtering the pcap file with `usb.transfer_type == 0x03`, this gives us **Bulk** type USB transfers only and clicking through some of the packets we can start to notice some cleartext commands and reports such as `home all axes`, `echo:SD card ok` and `echo:Marlin 2.1.2`.  Looking through these, we can notice a pattern; `usb.src` `2.2.6` is the device talking back to the host, sending acknowledgments - these are most probably not useful to us here.  On the other hand filtering for `usb.dst == 2.2.2` returns packets being sent by the host to the device.  The `usb.capdata` field of each packet contains a series fo codes starting with the character `G`, for example `G` X32.473 Y104.771 E2.27411`.

<img width="1253" height="491" alt="image" src="https://github.com/user-attachments/assets/5a4b88ec-2698-4af9-b704-4885221a36af" />

This is **G-Code** (or _Geometric Code_) which is commonly used to control CNC machines and 3D printers.  We can see the entire conversation using the Wireshark filter `usb.transfer_type == 0x03  and usb.dst == 2.2.2 and usb.src == host and usb.capdata` but unfortunately Wireshark does not have a "Follow Conversation" function for USB streams, so I turned to `tshark` instead:

```powershell
'C:\Program Files\Wireshark\tshark.exe' -r .\MFA.pcapng -Y "usb.transfer_type == 0x03  and usb.dst == 2.2.2 and usb.src == host and usb.capdata" -T fields -e usb.capdata > gcode_hex.txt
```

This gave me a text file with the raw hex data from the filtered capture.  I could then upload this to [CyberChef](https://gchq.github.io/CyberChef/) and run the **From Hex** recipe on it.  I saved the output to a file named `printer.gcode` and then uploaded that file to this [Online GCode Viewer](https://gcode.ws/) which rendered it into a 3D model clearly showing the MFA code we were after; `7694-3018`!  Fantastic stuff!

<img width="1033" height="765" alt="image" src="https://github.com/user-attachments/assets/8f08a9f0-85f8-4d2d-8ede-4965c9a300c0" />

Sure enough - HomeForge accepts the code as our MFA token and we are presented with a nice big red button that reads **EMERGENCY STOP** - just click on it to stop the printer and complete the challenge!


<img width="1222" height="282" alt="image" src="https://github.com/user-attachments/assets/0f0770a9-f247-4733-b249-4a252bbedc16" />

 #
[<<< Previous Objective (16 - Holiday Portal)](OBJECTIVE%2016%20-%20Holiday%20Portal.md)|.........................................................| [Next Objective (18 - Kubernetes Introduction) >>>](OBJECTIVE%2018%20-%20Kubernetes%20Introduction.md)|
:-|--|-:
