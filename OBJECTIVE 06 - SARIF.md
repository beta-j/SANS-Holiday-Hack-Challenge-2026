# OBJECTIVE 6 - SARIF #
| | |
|---|---|
| **Difficulty** | ❄️ |
| **Category** | Secure code review (SARIF) |
| **Tools** | Browser, text editor |
| **Weakness (CWE)** | CWE-89, CWE-798 (hard-coded secret), insecure logging — remediated |
[Direct Link](https://sarif.2026.holidayhackchallenge.com)


## OBJECTIVE : ##
>Help Wunorse Openslae on the Castle Approach clean up the gift registry's security scan: every finding properly fixed, not just hidden.  

## HINT: ##
<details>
  <summary>Hint provided for Objective 6</summary>
  
>- A SARIF finding doesn't just name a problem. It points at a file, a line, and a rule. Start where it points.

</details>

  

## PROCEDURE : ##

This about as easy as an objective gets - we're given a vulnerable bit of code, we're told where the vulnerabilities are (including the line number) and how to fix them!

A few copies & pastes later we can submit the final cleaned-up code: 


```diff
# registry.py – North Pole Gift Registry System
# ElfScript Runtime v2.4  |  Property of S. Claus Enterprises
# Last security review: pending (ClausCode AI ran out of tokens)

import sqlite3
import os
import hashlib
import base64

# ── Configuration ───────────────────────────────────────────────────────────
- SECRET_KEY = "santaIsReal2024!"
+ SECRET_KEY = os.environ.get('SECRET_KEY')   # Removed the cleartext password and replaced it with an environment variable
DATABASE   = "gift_registry.db"


def find_gifts_for(recipient):
    """Return all gifts registered for a given recipient."""
    conn   = sqlite3.connect(DATABASE)
    cursor = conn.cursor()
    results = cursor.execute(
-        f"SELECT gift_name, sender FROM gifts WHERE recipient = '{recipient}'"
+        "SELECT gift_name, sender FROM gifts WHERE recipient = ?", (recipient,) # replaced f-string with paramterized query
    ).fetchall()
    conn.close()
    return results


def add_to_list(name, status):
    """Add a name to the Naughty-or-Nice list."""
    conn   = sqlite3.connect(DATABASE)
    cursor = conn.cursor()
    cursor.execute(
        "INSERT INTO list (name, status) VALUES (?, ?)", (name, status)
    )
    conn.commit()
    conn.close()


def log_delivery(location):
    """Append a delivery location to the sleigh flight log."""
-      os.system("echo Delivered to: " + location + " >> /var/log/sleigh.log")
+      open('/var/log/sleigh.log', 'a').write(f'Delivered to: {location}\n')  # replaced os.system() with Python file I/O with arguments supplied as list



def get_secret_list():
    """Return the full secret gift manifest (admin only).

    The file is stored base64-encoded and authenticated with an HMAC derived
    from SECRET_KEY using SHA-256. Raises ValueError if the key is wrong or
    the file has been tampered with.
    """
    key = hashlib.sha256(SECRET_KEY.encode()).digest()
    with open("secret_list.txt", "rb") as f:
        stored_mac, encoded = f.read().split(b"\n", 1)
    data = base64.b64decode(encoded)
    expected_mac = hashlib.sha256(key + data).hexdigest().encode()
    if not hmac_equal(stored_mac, expected_mac):
        raise ValueError("Integrity check failed — wrong SECRET_KEY or file tampered.")
    return data.decode()


def hmac_equal(a: bytes, b: bytes) -> bool:
    """Constant-time comparison to prevent timing attacks."""
    return hashlib.sha256(a).digest() == hashlib.sha256(b).digest()
```

<img width="537" height="438" alt="image" src="https://github.com/user-attachments/assets/bddf250c-c08c-4d6e-83bf-d9e097e918c9" />


#
[<<< Previous Objective (05 - DTMF)](OBJECTIVE%2005%20-%20DTMF.md)|.........................................................| [Next Objective (07 - Holiday Hack Hero) >>>](OBJECTIVE%2007%20-%20Holiday%20Hack%20Hero.md)|
:-|--|-:

