# OBJECTIVE 2 - SQL Injection #
| | |
|---|---|
| **Difficulty** | ❄️ |
| **Category** | Web — SQL injection |
| **Flag / Answer** | _(flag recovered from the to-do lists)_ |
| **Tools** | Browser |
| **Weakness (CWE)** | [CWE-89 — SQL Injection](https://cwe.mitre.org/data/definitions/89.html) · report finding [**NP-02**](PENTEST-REPORT.md#np-02) |
[Direct Link](https://sqli.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Sparkle Redberry in the Antechamber is helping Angel and Tinsel, who are locked out of the North Pole Task Tracker. Help them get back in and recover both to-do lists.

#  

## PROCEDURE : ##
First let's find an account that we know is still valid.  We can do this by taking the list of [elf-names.text](/Assets/elf-names.txt) that Sparkle gave us and trying them against the `Username` field of the Sign-Up form which conveniently lets us know when a username is already in use.

<img width="1077" height="535" alt="image" src="https://github.com/user-attachments/assets/c206afef-254a-49d9-a329-8727e028c945" />


The Objective's title is a pretty clear indication of what we need to do to retrieve the To-Do Lists now.  
Back in the Login page, entering a `'` as a password returns an error saying `Database error:unrecognized token:"''')"` and if we try a string like `'TEST` we get an error saying `Database error: near "TEST": syntax error` - the structure of these error message indicates that the back-end database is most likely SQLite. 

<img width="940" height="458" alt="image" src="https://github.com/user-attachments/assets/a4cb8a98-4412-43bc-90c4-8c2980f67573" />

With these two error messages we can figure out the correct SQLi string we can use to make the search query always return true.  The second error shows that the first `'` in our password is not considered as part of the search query and is most likely closing off a previous `'`.  The first error also returns a closing parenthesis `)` which indicates that the password string is inside ellipses which we need to close.

Armed with the above we can pass on the following SQLi string: `') OR 1=1 --`

Most likely the SQL looks something like the following:
```
SELECT * FROM users WHERE username = (USER_INPUT) AND password = (PASSWORD_INPUT);
```

When we pass the valid username and the SQLi string, this becomes:
```
SELECT * FROM users WHERE username = ('angel') AND password = ('') OR 1=1 --);
```

This always returns TRUE and the system lets us in :)

Retrieving the To-Do Lists for all users is pretty-much the same drill now, only this time around it's `'OR 1=1 --` (without the closing elipse).  This returns everyone's to-do list entries - including an interesting one that contains a flag :)

<img width="947" height="852" alt="image" src="https://github.com/user-attachments/assets/2f302315-edee-422b-939a-deecf4f7095a" />


#
[<<< Previous Objective (01 - Holiday Hack Orientation)](OBJECTIVE%2001%20-%20Holiday%20Hack%20orientation.md)|.........................................................| [Next Objective (03 - The Shared Responsibility Sorting Game) >>>](OBJECTIVE%2003%20-%20The%20Shared%20Responsibility%20Sorting%20Game.md)|
:-|--|-:


