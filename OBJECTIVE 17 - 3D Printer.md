# OBJECTIVE 17 - 3D Printer #
Difficulty: ❄️❄️❄️❄️

## OBJECTIVE : ##
>Help Piney Sappington in the Subterranean Chamber stop a print farm that won't stop printing. Its admin panel is locked behind two-factor, and the emergency stop is behind that.

[Direct Link](https://printer.2026.holidayhackchallenge.com/)
#

## HINTS: ##
<details>
  <summary>Hints provided for Objective 17</summary>
  
>-  A hidden device might have its own camera feed, and whatever passes over its wires can be captured. Between what you see and what you capture, a credential is bound to show up.
>-  The firmware behind a device often names APIs the dashboard never shows you. Pull it apart and read what it says about itself.


</details>

#  

## PROCEDURE : ##

For this challenge we are pointed towards a 'HomeForge' 3D-Printer management portal.  The home page has links to three other pages: **Changelog**, **Maintenance** and **Admin**.  The admin and maintenance portals are both password protected - so we'll put those aside for now.  The Home page includes link to 'live feeds' of the 3D-Printers going about their job - although they appear to all be static MP4 files on a loop.  The Home page also shows us that there are four printers named `Printer1`, `Printer2`, `Printer3` and `Printer4` running Firmware Version 1.2.4 and one printer named `MFA` that is on an older firmware version; 1.2.2 which also happens to be in a _Stalled_ status.  Interestingly, if you try to watch the 'live feed' for the `MFA` printer the dashboard throws an error citing _"Hidden for security reasons - Security policy SEC-448 prevents remote monitoring_.

Looking at the **Changelog** page it lists three firmware versions, each with a download link, but the only link that works is the one for [firmware_arm.1.2.4.bin](Assets/firmware_arm.1.2.4.bin).  If we run `strings` on this firmware file two things stand out right away.  Somewhere near the top of the `strings` output there's a list of API endpoints:

```
┌──(kali㉿kali)-[~/Downloads]
└─$ strings firmware_arm.1.2.4.bin | grep api
/api/devicelist
/api/pause
/api/abort
/api/print
/api/feed
/api/status
```

and almost towards the very end of the list we can see some interesting IPs and a string that looks suspiciously like a password:

```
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

The dashboard only ever uses `/api/status`, `/api/info` and `/api/feed`. The firmware reveals three control endpoints the UI never shows: `/api/abort`, `/api/pause`, `/api/print` and `/api/devicelist`. The API pattern is `/api/<endpoint>/<device>`.  Let's start by exploring the `/api/devicelist` API endpoint by pointing our browser towards `https://printer.2026.holidayhackchallenge.com/api/devicelist`.  The API returns the following JSON:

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

That's interesting - there appears to be a sixth device named `Maintenance` that is not exposed on the dashboard.  Since the functioning printers' live feeds are all accessible at `/static/<DeviceName>.mp4`, let's see if the same exists for the `Maintenance` device at `https://printer.2026.holidayhackchallenge.com/static/Maintenance.mp4`.  Bingo!  That points to a camera feed showing an elf holding a sticky-note with a username and password, presumably for the maintenance portal:

<img width="891" height="683" alt="image" src="https://github.com/user-attachments/assets/d041e3bc-cc01-4aa1-8b12-38b7f64f84ba" />

Now if we log in to the maintenance portal with these newly-discovered credentials, we have access to Power ON/OFF the printers and to download a _USB Diagnostic Capture_ for each one.  Nevertheless, the only USB Diagnostic link that works is the one for the `MFA` printer - so that' most probably where we should look next.  Clicking the link downloads a [MFA.zip](Assets/MFA.zip) file which contains a `MFA.pcapng` capture file that we can open and explore using [WireShark](https://www.wireshark.org/).


<img width="1222" height="282" alt="image" src="https://github.com/user-attachments/assets/0f0770a9-f247-4733-b249-4a252bbedc16" />

 #
[<<< Previous Objective (15 - Decrypt the Naughty-Nice List)](OBJECTIVE%2015%20-%20Decrypt%20the%20Naughty-Nice%20List.md)|.........................................................|[Next Objective (Ending Epilogue and Thanks) >>>](_ENDING%20EPILOGUE%20%26%20THANKS%20.md) |
:-|--|-:
