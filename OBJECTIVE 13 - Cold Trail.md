
# OBJECTIVE 13 - Cold Trail #
Difficulty: ❄️❄️

[Direct Link](https://gatexor.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Bow Ninecandle in the Antechamber has a security console full of red alerts. Sort the real ones from the noise, piece together who did what, and enter your answer in your badge. The console opens after five completed challenges and a full chat with Bow.



#

## HINTS: ##
<details>
  <summary>Hints provided for Objective 13</summary>
  
>-  Don't chase every red alert. Group the alerts into the incident they belong to, and sort them by time. The earliest one usually names the account or device everything else is about.


</details>

#  

## PROCEDURE : ##

### Onboarding: size up the estate ###
>Open the Device Inventory (Assets > Devices) and report the total number of devices in the NP-SOC estate.

Just go the assets page and we can see that the Total number of assets is **154**

### Onboarding: locate the domain controller ###
>Find the primary domain controller np-dc-01 in the inventory and report its private IP address.

We can search for `np-dc-01` in the search box under Assets > Devices to see that its IP address is **10.10.2.10**


### Onboarding: walk the device timeline ###
>Open np-it-01 and use its Timeline. Find the PsExec (lateral-movement) activity and report its MITRE technique ID.

Search for `np-it-01` under Assets > Devices, click on its name and navigate to 'Timeline'.  Use the search box to find `psexec` and it returns a single event created on `Dec 21, 2026, 10:00:00 AM`.  The 'Additional Information' column lists the associated MITRE Sub-Technique as **T1021.002**

### Onboarding: filter the alert queue ###

>Open the Alerts queue and filter to Medium severity. One of the two Medium alerts flags a suspicious PowerShell command line: open it and name the .ps1 script that was executed.

Navigate back to the dashboard and go to Investigation & Response > Incidents & alerts > Alerts.  Use the drop-down filter to select 'Medium'.  This leaves us with two medium-severity alerts; "Suspicious PowerShell command line" and "Use of a known lateral-movement tool (PsExec).  For this objective we're interested in the first one - so click on its name and look at the information listed under the 'Command line' heading: `powershell.exe -NoProfile -ExecutionPolicy Bypass -File "C:\ProgramData\NPSOC\Scripts\Invoke-WinterPatch.ps1" -Ring Production`.  So the name of the .ps1 script we're looking for is **Invoke-WinterPatch.ps1**.


 #
[<<< Previous Objective (12 - Microsoft KC7)](OBJECTIVE%2012%20-%20Microsoft%20KC7.md)|.........................................................| [Next Objective (14 - Elf Stack) >>>](OBJECTIVE%2014%20-%20Elf%20Stack.md)|
:-|--|-:



