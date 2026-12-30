# OBJECTIVE 15 -  Holiday Hack Z: Freezer Dream Tournament #
| | |
|---|---|
| **Difficulty** | ❄️❄️❄️ |
| **Category** | Game hacking — reverse engineering |
| **Tools** | `gdsdecomp`, CyberChef, Python |
| **Weakness (CWE)** | [CWE-321 — Hard-coded Crypto Key](https://cwe.mitre.org/data/definitions/321.html) · report finding [**NP-15**](PENTEST-REPORT.md#np-15) |
[Direct Link](https://hhz.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Garland Candlesticks is listening by the oasis in front of the pyramid. Tell Garland about your long trek across the Snohara Desert, the nap in a snowdrift, and that extraordinary tournament dream. Play Holiday Hack Z: Freezer Dream Tournament and show how it ends.

#

[Direct Link](https://hhz.2026.holidayhackchallenge.com/)

## HINTS: ##
<details>
  <summary>Hints provided for Objective 15</summary>
  
>-  If a boss fight feels mathematically unwinnable, it probably is. Look at what the game trusts about your save data, not at your combo timing.
>-  Whatever checks your save's signature ships inside the game itself. A packaged web game keeps its assets somewhere extractable.

</details>

#  
## Attack chain at a glance

```mermaid
flowchart TD
    A[Download statemanagers.pck] --> B[Decompile → save_file_manager.gd]
    B --> C[Recover _SIGNING_KEY + encode format]
    C --> D[Decode save: base64 → drop 9-byte header → zlib inflate → JSON]
    D --> E[Edit health values]
    E --> F[Re-encode + HMAC with recovered key]
    F --> G[Upload forged .hhz → accepted]
```

#

## PROCEDURE : ##

Let's start by switching to Dev Tools in the browser to see what the app is doing.  We can immediately see that the app is loading a number of .js files; `HHZ-Tournament.js`, `HHZ-Tournament.pack-fetch.js`, `HHZ-Tournament.audio.position.worklet.js` and `HHZ-Tournament.audio.worklet.js` - all of these contain several references to the **Godot Game Engine** specifically to **Version 4.6**.  The app also loads a file named `HHZ-Tournament.wasm` which contains web assembly code.  

Looking at the **Network** tab in Dev Tools, we can also see that the app is loading several .pck files such as `HHZ-Tournament.fighter-astrotroll.2ae641f11ac64f7b.pck` and `HHZ-Tournament.pack4-remainder.4fb2f8225f212505.pck` - these 'packs' are loaded gradually at different points throughout the game.  However the initial files that are loaded at the very start are `HHZ-Tournament.pck` and `statemanagers.pck`, so if some kind of save-signature check runs at the start, we can expect it to be in one of these two files.

At this point it makes sense to start looking inside `statemanagers.pck` which we can download directly from [https://hhz.2026.holidayhackchallenge.com/statemanagers.pck](https://hhz.2026.holidayhackchallenge.com/statemanagers.pck).  To get to the contents of the file we can use a Godot decompiler such as [gdsdecomp](https://github.com/GDRETools/gdsdecomp) which allows us to run a 'recovery' on the .pck file to extract all its component files and decompile any .gdc scripts.  This gives us a number of files and directories - with the most interesting stuff under the `autoloads` directory where one filename in particular stands out: `save_file_manager.gd`.

```dos
Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
-a----        28/11/2026     11:25           3503 audio_bus_manager.gd
-a----        28/11/2026     11:25             20 audio_bus_manager.gd.uid
-a----        28/11/2026     11:25          16964 save_file_manager.gd
-a----        28/11/2026     11:25             20 save_file_manager.gd.uid
-a----        28/11/2026     11:25           9443 settings_manager.gd
-a----        28/11/2026     11:25             20 settings_manager.gd.uid
-a----        28/11/2026     11:25           1818 ui_sfx_manager.gd
-a----        28/11/2026     11:25             19 ui_sfx_manager.gd.uid
```

We can open `save_file_manager.gd` in a normal text editor and have a look through it.  On line 287 there is an interesting string variable assignment that stands out:

```gd
const _SIGNING_KEY := "SaNtA-sNoWbAlL-jAcK-fRoSt-2026!"
```

Just a few lines above it (lines 251-278) we find a `decode_save` function that runs when a save file is uploaded and base-64 decodes the file and then calculates an HMAC-SHA256 hash over the payload using the `_SIGNING_KEY` we just discovered.   While HMAC is a strong message authentication code, it relies entirely on the assumption that the signing key is kept secret from the client.  However in this case the signing key is stored client-side within `statemanagers.pck`!

`save_file_manager.gd` also conveniently contains a function named `encode_save` (lines 229 to 246) which tells us exactly how a save file should be structured and encoded

```gd
# ── Encoding ───────────────────────────────────────────────────────────────
func encode_save(data: Dictionary) -> String:								# Take the game-state data and return as a string
	var json_str := JSON.stringify(data)									# Serialise the dictionary into a JSON text string		
	var json_bytes := json_str.to_utf8_buffer()								# Encode text as raw UTF-8 bytes
	var payload := json_bytes.compress(FileAccess.COMPRESSION_DEFLATE)		# Compress JSON bytes to create the 'payload'
	var sig_hex := _hmac_sha256_hex(payload, _SIGNING_KEY)					# Compute HMAC-SHA256 on the 'payload' using the _SIGNING_KEY
	var header := PackedByteArray()											# Create the file-header appending 48 48 5A 01 (HHZ\x01) as a file-type marker
	header.append_array(_SAVE_MAGIC)										 
	header.append(SAVE_SCHEMA_VERSION)										# Append one byte to indicate the schema version: 1
	var len_bytes := PackedByteArray()										# Append a 4-byte little-endian integer holding the payload's length
	len_bytes.resize(4)
	len_bytes.encode_u32(0, payload.size())
	header.append_array(len_bytes)
	var blob := PackedByteArray()											# Concatenate: Header + Payload + Signature
	blob.append_array(header)
	blob.append_array(payload)
	blob.append_array(sig_hex.to_utf8_buffer())								# signature is appended as 64 ASCII hex characters
	return Marshalls.raw_to_base64(blob)									# Base64 encode everything and return it.	
```


Trying to decompile `HHZ-Tournament.pck` doesn't lead anywhere as it is encrypted with a 64-hex-char key, but in any case it looks like we may already ahve everything that we need inside `statemanagers.pck`.

At this stage we have enough information to try to decode and manipulate a save file.  We can generate a sample game save by playing the game in tournament mode and then clicking on the 'Save Game' button in the app menu.  This generates a .hhz file which contains a base-64 encoded string (as expected from the function above) similar to the following:

```
SEhaAQEjBAAAeJztWFtv2zYU/iuDnu3CduzEzltfCrTpw4oNGIahICjySGJNkSovdrQg/32H1MWyYyVb0wIbZtgPMs/Hj+f6ydJDQg2jHAjTygnlgVSguFB5cptRaWHS2UFmJNXKW0KZEzsYt4OiqQR+CnBGgCUGSipU5L9Ck3VGE+urShtHSmq2Nrn94/Op4aun3FDlktvZJGHUeirJF8q2PcAVBmyhJbfjEG/U0fGIg/uKKg6cOI1WWkI4ovU6EwopQEFZE8Fbt4aL1lEHR+vxPOQw9bHHA6tQIa7TFA8AGm1oIpk2DDAjuWCEZg4MKYW1z+3AQBFFnYOycoP0D6BVQS2c1m9ol7RGDowMExbjS24fHgPE2FAexwpSeosuRSSe4YxHCmFJw5KJvDikUGIVSbUDkqJXEsheq97WHsUKatAfvBLIllBJU9wExiq9T6mUyRlk59gBTVjNkB97AFyXXOLFoQN7oLdYbaZNkwWtbOAJ1Dl0wWDZ8i60x757cSNBC9cloYJURmdCDmYgtmvoX1KIkDoDdBtrP7AYCMvnO7GBGai0FcGvPoq486T/VfQm1rtzmnljsPMGyMUk4ZAhy/nOV2DyOl4WQKUr4qVgwDDJ25BRLaWwwZMSJEA72ueoRgsXusLoP+FQ9JLek+7k+WzWLHTnx4UwhEj3tqP76ZdBIwTPOAknHGeky1Wl92B8hfsDuvnR0hMOqc8yQk05GI3zmNPp7FBC7bxUI8thF5LUL5hHHDgBoVTmORZhzBMF9440XYvF4D62cpOK5xDd4QOc3oHhZigHTywkuAaGpkKKM/GN4EYCHUO/FHEjbgaakHrhwYXQ9d30OGrjALaqfMZ6bBGK6TJ0DuoTNlcwotw9JAvsxtWbGV6G7wFfovt96wX0YhI/iGgcbHrsWF8bC2phUOeQlKY4YZTOYuLEx0FrxPfU1oYwXH46lrgvCK/Ge5+KkcY7WCK9yAUOB86ldXWqTZ4Mpz75fLoN7473TcMMl/tb33fT4P+A0LYePFXaq7+ltIuB1K5eI7VdDV8hrx9biouiXhS1V9TW/mMk9WUpvZrM8fOvlNL/k8qN/Z2c/2ORi4Lz7TJ3fIv6dq17Z2bIs254LoJ3EbwfL3jPqNxF3i7yFuVt8Kf7VfL2fshzkbeLvF3k7Vje2kfavVDNu2HjVfsmsxDWaVO3LDQ84O5VINHbMInJbv7G3zn37kP5sfht9zv/+W5lNpvqwxdesc3a/1rQT+u3Xz9NxV1p6nXScHCS42BiZniYTjwZ1512VB48cB6PFbjSuMHxmboTpt5kYSAGXkkdB/vwDnQLdXygX7JNtoHr9ZQt09V0CWuYrtk1TIGt0nTN2XLGM/RgseQbumZ0epNeI4wt+ZTeMDZNFzO+Xt1kS1iw8PCPvWfjoMwf/wK0tA7sZTE1ZWIyOTYyNDUxODZjOTM1ZDgxMjcwMmJmZDE2NDQ3MjUzZmI3Y2MxOWQxOTBkM2NiOGI1MjJjYzcwYWFmZg==
```

At this stage we can write a script to decode the save game, or use [CyberChef](https://gchq.github.io/CyberChef/) with the following recipe:

```
From_Base64('A-Za-z0-9+/=',true,true)
Drop_bytes(0,9,false)
Zlib_Inflate(0,0,'Adaptive',false,false)
JSON_Beautify('    ',false,true)
```

Effectively this recipe, decodes the string from base64 and drops the first 9 bytes of the string (corresponding to the header - "file-type + schema + length").  This leaves us with the compressed payload + signature.  We can use the 'to hex' function in CyberChef to see that the payload starts with `78 9c` which indicates that it is zlib-wrapped and which we can therefore decompress using 'ZLib Inflate', to get a nice clean JSON output with nice descriptive variable names.

Now to create our forged save-game file....  We can paste the decoded JSON output to a text editor and change our maximum health to `999` by editing `"max_health": 999,` and `"health": 999,` under `player_character_state`.  This will give us a nice HP advantage over all the opponents.  To make things even easier, we can set our enemies health to `1` by finding each opponent listed under `pve_opponent_states` and changing "max_health": 1,` and `"health": 1,`.  I saved the revised JSON to a [save.json](Code/save.json).

We can now encode our save file to the format expected by the game.  For this I used a Python script; [encode_hhz.py](Code/encode_hhz.py) that I asked [Claude](https://claude.ai) (Opus 4.8) to write for me.  The script takes our modified json file and gives us the properly packaged and encoded save file that we can upload to the game:

```powershell
PS D:\SANS Holiday Hack\SANS Holiday Hack 2026> python.exe .\encode_hhz.py  .\save.json forged.hhz
wrote forged.hhz (1512 base64 chars)
```

From here on, it's quite straightforward, just load the save file we just created and you will find that your opponents only have 1 HP while you have 999.  This allows you to very quickly defeat Luigi, Fr0sty8org and Icecracker.  When you reach Astro Troll he will have 100 HP (not 1) but you still have enough of an advantage to beat him and Jack frost after him...simply keep using 'Charge' followed by 'Magic' until you win the game...easy!

<img width="1654" height="917" alt="Unfair Health Advantage" src="https://github.com/user-attachments/assets/52bc482f-4d70-4e43-a7c0-ae564ae9033c" />

<img width="1660" height="933" alt="image" src="https://github.com/user-attachments/assets/aa699be3-4991-4b80-b9a4-ade23418d8d2" />

This objective teaches us that **Integrity is not equal to Authority**.  A valid signature only proves that a given piece of data was produced by somebody who holds the key - but that does not necessarily mean that the data itself is legitimate.  Signing/validation keys should always be kept server-side and validations should be done somewhere that the client can't inspect.


 #
[<<< Previous Objective (14 - Santa's Game of Ice)](OBJECTIVE%2014%20-%20Santas%20Game%20of%20Ice.md)|.........................................................| [Next Objective (16 - Holiday Portal) >>>](OBJECTIVE%2016%20-%20Holiday%20Portal.md)|
:-|--|-:
