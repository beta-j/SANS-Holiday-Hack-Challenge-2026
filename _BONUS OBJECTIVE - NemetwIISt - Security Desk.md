# BONUS OBJECTIVE - NemetwIISt: Security Desk #
| | |
|---|---|
| **Difficulty** | N/A |
| **Category** | Security Operations |
| **Tools** | Browser |
| **Weakness (CWE)** | [CWE-94: Improper Control of Generation of Code ('Code Injection')](https://cwe.mitre.org/data/definitions/94.html), reached through a path traversal ([CWE-22](https://cwe.mitre.org/data/definitions/22.html)). |
[Direct Link](https://nemetwiist-soc.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Chris Davis on the Castle Approach says the NemetwIISt break-in left a trail all over the store's logs. Open the Security Desk, work the case file, and show exactly how the store got hit.


#  

## PROCEDURE : ##
The Security Desk gives us six evidence files from the server `TWIIST-WEB01` and five questions to answer. I started with `case-notes.txt`, where the previous analyst left three useful pointers:
 
- The store only has one ASP.NET page of its own (`order-archive.aspx`), so any other compiled page needs explaining.
- Something in the proxy log is asking for a path under `C:\Windows`, and some of those requests came back `200`.
- The proxy log and Sysmon export are in **UTC**, but the ASP.NET temp folder listing is in **server local time**.
 
### 1. Who took it? ###
>Which IP address walked out with the coupon archive?
 
I filtered the proxy log for the odd requests under `C:\Windows`:
 
```bash
grep 'Windows/WinSxS' edge-access.log.txt | grep -oP '^\S+|HTTP/1.1" \K\d+ \d+' | paste - - | sort | uniq -c
```
 
Three different addresses sent the same style of exploit, but with very different results:
 
| Source IP | Exploit requests | Result |
|---|---|---|
| 192.0.2.146 | 18 | All `404`: a scanner that never got in |
| 198.51.100.23 | 3 | Two `404`, one `200` with **25 bytes**: proved code execution, then left |
| 203.0.113.77 | 4 | Two `404`, one `200` with 25 bytes, then one `200` with **163,382 bytes** |
 
A 25-byte reply is only a test message. The 163,382-byte reply is the archive leaving the building, so the answer is **203.0.113.77**.
 
Listing everything that address did gives us the whole story:
 
```bash
grep '^203.0.113.77 ' edge-access.log.txt
```
 
| Time (UTC) | Activity |
|---|---|
| 03:38:02 - 03:38:24 | Looks at the home page, `/api/health` and `/order-archive.aspx` |
| 03:40:55 - 03:41:02 | Two failed exploit attempts (`404`) |
| 03:41:09 | Third attempt works (`200`, 25 bytes) |
| 03:41:55 | Archive delivered (`200`, 163,382 bytes) |
| 03:43:14 - 03:43:29 | 37 `POST /redeem` requests: 36 replies of 147 bytes, then one of 122 bytes |
| 03:44:32 | `POST /api/orders` |
 
The last two rows look like the thief trying stolen coupon codes one after another until one was accepted, and then placing the order. The log doesn't show the request bodies, so that part is inferred from the response sizes and the timing.
 
### 2. How did they get in? ###
>Which CVE did the intruder exploit?
 
URL-decoding the 03:41:09 request shows Visual Basic code hidden in the request path. `%E2%80%A8` is a Unicode line separator, and `%E2%80%9C` / `%E2%80%9D` are curly quotes (shown as straight quotes below). The interesting part is:
 
```vb
Shared Sub New
Dim r=HttpContext.Current.Response
r.Write("NEMESIIS-R")
r.Write("CE:")
r.Write(System.Environment.MachineName)
r.Headers("X-NemesIIS")="aba166a7"
```
 
So the exploit signs its own work: `NEMESIIS-RCE:` followed by the machine name. That also accounts for the 25-byte reply: `NEMESIIS-RCE:` is 13 characters and `TWIIST-WEB01` is 12.
 
Searching for "NemesIIS" leads to **CVE-2026-142748**, an unauthenticated remote code execution flaw in classic ASP.NET, patched by Microsoft in December 2026. The attacker's request path reaches a `default.aspx` that ships with Windows under `WinSxS`, and code in that path gets compiled and run when IIS builds the page.
 
The two `404`s fit this too. The failed and successful requests point at different `WinSxS` version folders (e.g. `4.0.15713.0` failed and `4.0.15806.0` worked), so the attacker was guessing which build was installed.
 
### 3. What did they read? ###
>Which directory did the injected code read its loot from?
 
Decoding the 03:41:55 request the same way gives different code:
 
```vb
For Each f In IO.Directory.GetFiles(Replace("C:.ProgramData.TwIISt",".",ChrW(92)),ChrW(42),1):r.WriteFile(f):Next
```
 
- `ChrW(92)` is a backslash, so `Replace` turns `C:.ProgramData.TwIISt` into `C:\ProgramData\TwIISt`
- `ChrW(42)` is `*`, meaning every file
- `1` is `SearchOption.AllDirectories`, so subfolders are included too
 
The code then writes each file straight into the web response. The answer is **C:\ProgramData\TwIISt**.
 
### 4. What did it leave behind? ###
>IIS compiled the intruder's code into an assembly on disk. What is the file name of the one built from the request that delivered the archive?
 
This is where the clocks matter. `host-summary.txt` says the server is on Alaska time (UTC-09:00), so I added nine hours to each time in `aspnet-temp-files.txt`:
 
| Local time | UTC | Assembly | Explanation |
|---|---|---|---|
| 12/11 11:14:07 | 12/11 20:14:07 | `App_Web_tszj68jv.dll` | Before the log starts; same size (6656) as the later `order-archive.aspx` build |
| 12/11 16:17:43 | 12/12 01:17:43 | `App_Web_1sdazwy9.dll` | Test by 198.51.100.23 |
| 12/11 18:41:08 | 12/12 03:41:08 | `App_Web_hzcxva3p.dll` | Test by 203.0.113.77 |
| 12/11 18:41:54 | 12/12 03:41:54 | `App_Web_fch36zk3.dll` | **Archive theft** |
| 12/12 03:41:54 | 12/12 12:41:54 | `App_Web_76bbz18h.dll` | Decoy, see below |
 
The last row is a neat trap. If you forget to convert the time zone, `03:41:54` looks like a perfect match for the theft. In reality it was compiled at 12:41:54 UTC, just after `frostbyte-admin` opened `order-archive.aspx` in Notepad (12:39:35 UTC in the Sysmon export) and as a normal visitor requested that page.
 
The Sysmon data confirms the right one. At 03:41:53.993 UTC the IIS worker process `w3wp.exe` started the Visual Basic compiler `vbc.exe` with `fch36zk3.cmdline`. The answer is **App_Web_fch36zk3.dll**.
 
### 5. What would have stopped it? ###
>Which attribute is missing from the site's `<httpRuntime>` element that would have blocked this attack, even without the patch?
 
`web.config.txt` contains:
 
```xml
<httpRuntime maxRequestLength="8192" requestPathInvalidCharacters="" />
```
 
The analyst's notes say to opt the site in to 4.6.2-or-later runtime behaviour. That is done with **targetFramework**, which is missing here. Without it, ASP.NET falls back to its legacy path handling, which is what the exploit relies on. For example:
 
```xml
<httpRuntime targetFramework="4.8" maxRequestLength="8192" />
```
 
I also dropped `requestPathInvalidCharacters=""` in this example. That setting empties the list of characters ASP.NET refuses in a URL path, so it removes another layer of protection.
 
### Closing the case ###
 
| Question | Answer |
|---|---|
| Who took it? | `203.0.113.77` |
| How did they get in? | `CVE-2026-142748` |
| What did they read? | `C:\ProgramData\TwIISt` |
| What did it leave behind? | `App_Web_fch36zk3.dll` |
| What would have stopped it? | `targetFramework` |
 
With all five confirmed, the desk reports **"Case closed. Completion recorded at the North Pole."** It also leaves one loose end: nobody ever fixed the server, which leads back to the [NemetwIISt](_BONUS%20OBJECTIVE%20-%20NemetwIISt.md) store objective.
 
#
 
## LESSONS LEARNED ##
 
- **Response size matters as much as the status code.** Two addresses got a `200` from the exploit, but only one got 163 KB back.
- **Convert every source to UTC before building a timeline.** The decoy assembly only works on someone who skips this step.
- **`w3wp.exe` starting `vbc.exe` or `csc.exe` is worth an alert** when nobody has deployed or edited a page. It is normal straight after a change, so compare it with admin activity.
- **Keep the `Temporary ASP.NET Files` folder as evidence.** Collect it before cleaning up or rebuilding the server.
- **Patch, and set `targetFramework` as well.** The installed .NET version does not protect a site that has not opted in to the newer behaviour.
 
 #
[<<< Previous Objective (BONUS - NemetwIISt)](_BONUS%20OBJECTIVE%20-%20NemetwIISt.md)|.........................................................| [Next Objective (BONUS - Obtaining Custom Pyramid Hats) >>>](_BONUS_OBJECTIVE%20-%20Obtaining%20Custom%20Pyramid%20Hats.md)|
:-|--|-:
