# OBJECTIVE 11 - 5n4ck3y #
| | |
|---|---|
| **Difficulty** | ❄️❄️ |
| **Category** | Web — prototype pollution |
| **Flag / Answer** | _(vending code from the Badge Vault)_ |
| **Tools** | Browser dev-tools |
| **Weakness (CWE)** | [CWE-1321 — Prototype Pollution](https://cwe.mitre.org/data/definitions/1321.html) · report finding [**NP-11**](PENTEST-REPORT.md#np-11) |
[Direct Link](https://snackey.2026.holidayhackchallenge.com/)


## OBJECTIVE : ##
>Help Fitzy Shortstack in the Grand Gallery get a snack out of 5n4ck3y, a vending machine with opinions. Someone dropped a vend ticket nearby. That's a start.

## HINT: ##
<details>
  <summary>Hint provided for Objective 11</summary>
  
>-	The panel responds to what you enter, just not in words. Watch its lights closely, and think about older ways of sending a message with only on and off.
</details>


#  

## PROCEDURE : ##
The ticket can be found by walking through the doorway closest to Fitzy.  It is in the North-West corner of the room past the arch.

<img width="556" height="227" alt="image" src="https://github.com/user-attachments/assets/76957582-f741-421a-9325-1256f166b622" />

We can use the code on the ticket `1337` on the snack machine and it starts to transmit a message in Morse Code.  Finally my radio amateur license has come in handy!  The message reads: **Y0UR4H4CK3RH4RRY**.  We can now use this code to unlock the **SN4CK3Y MAINTENANCE CONSOLE** on Fritzy's other side.

<img width="1022" height="605" alt="image" src="https://github.com/user-attachments/assets/47b5d535-39b8-41a6-b10a-ecd8e497434a" />

After authenticating to the maintenance console, I was assigned a guest session. The Badge Vault required administrator privileges to reveal the vending code.  The console provided a Machine Preferences feature that accepted JSON input and deep-merged it into the server's configuration through POST `/api/config`.

A hint suggested that the vault checked an `isAdmin` property and referenced JavaScript's ability to inherit properties from prototypes.

I exploited this by entering the following JSON into the Machine Preferences field:

```json
{
  "__proto__": {
    "isAdmin": true
  }
}
```
I clicked Save preferences, followed by Re-check Vault access.

The exploit succeeded immediately, granting access to the Badge Vault and revealing the vending code needed to get a badge and complete the objective.

<img width="903" height="624" alt="image" src="https://github.com/user-attachments/assets/2eb6a449-1bfb-468a-9680-90cd16173227" />

<img width="1178" height="399" alt="image" src="https://github.com/user-attachments/assets/bb2aecca-dd33-439b-b68a-acc1009488d5" />


The vulnerability occurs because the application performs an unsafe deep merge of user-controlled JSON. The `__proto__` property can be abused to modify an object's prototype, causing other objects to inherit attacker-controlled properties.  By injecting `"isAdmin": true` into the prototype chain, the application's authorization check treated the guest session as having administrator privileges.

Prototype pollution can lead to authorization bypasses when applications trust inherited object properties for security decisions. Dangerous keys such as `__proto__`, `constructor`, and `prototype` should always be rejected during object merging, and explicit, server-controlled authorization checks should be used wherever possible.

 #
[<<< Previous Objective (10 - 3D Jigsaw Pyramid)](OBJECTIVE%2010%20-%203D%20Jigsaw%20Pyramid.md)|.........................................................| [Next Objective (12 - Race Condition) >>>](OBJECTIVE%2012%20-%20Race%20Condition.md)|
:-|--|-:
