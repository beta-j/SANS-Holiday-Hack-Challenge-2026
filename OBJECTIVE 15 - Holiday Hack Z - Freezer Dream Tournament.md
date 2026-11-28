# OBJECTIVE 15 -  Holiday Hack Z: Freezer Dream Tournament #
Difficulty: ❄️❄️❄️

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

## PROCEDURE : ##

Let's start by switching to Dev Tools in the browser to see what the app is doing.  We can immediately see that the app is loading a number of .js files; `HHZ-Tournament.js`, `HHZ-Tournament.pack-fetch.js`, `HHZ-Tournament.audio.position.worklet.js` and `HHZ-Tournament.audio.worklet.js` - all of these contain several references to the **Godot Game Engine** specifically to **Version 4.6**.  The app also loads a file named `HHZ-Tournament.wasm` which contains web assembly code.  Looking at the 'Network' tab in Dev Tools, we can also see that the app is loading several .pck files such as `HHZ-Tournament.fighter-astrotroll.2ae641f11ac64f7b.pck` and `HHZ-Tournament.pack4-remainder.4fb2f8225f212505.pck` - these 'packs' are loaded gradually at different points throughout the game.  However the initial files that are loaded at the very start are `HHZ-Tournament.pck` and `statemanagers.pck`, so if some kind of save-signature check runs at the start, we can expect it to be in one of these two files.

At this point it makes sense to start looking inside `statemanagers.pck` whcih we can download directly from [https://hhz.2026.holidayhackchallenge.com/statemanagers.pck](https://hhz.2026.holidayhackchallenge.com/statemanagers.pck).  To get to the contens of the file we can use a Godot decompiler such as [gdsdecomp](https://github.com/GDRETools/gdsdecomp) which allows us to run a 'recovery' on the .pck file to extract all its component files and decompile any .gdc scripts.  This gives us a number of files and directories - with the most interesting stuff under the `autoloads` directory where one filename in particular stands out: `save_file_manager.gd`.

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

Just a few lines above it (lines 251-278) we find a `decode_save` function that runs when a save file is uploaded and base-64 decodes the file and then calculates an HMAC-SHA256 hash over the payload using the `_SIGNING_KEY` we just discovered.   While HMAC is a strong cryptographic hash function, it relies entirely on the assumption that the signing key is only known by the server.  However in this case the signing key is stored client side within `statemanagers.pck`!

`save_file_manager.gd` also conveniently contains a function named `encode_save` (lines 229 to 246) which tells us exactly how a save file should be structured and encoded

```gd
# ── Encoding ───────────────────────────────────────────────────────────────
func encode_save(data: Dictionary) -> String:
	var json_str := JSON.stringify(data)
	var json_bytes := json_str.to_utf8_buffer()
	var payload := json_bytes.compress(FileAccess.COMPRESSION_DEFLATE)
	var sig_hex := _hmac_sha256_hex(payload, _SIGNING_KEY)
	var header := PackedByteArray()
	header.append_array(_SAVE_MAGIC)
	header.append(SAVE_SCHEMA_VERSION)
	var len_bytes := PackedByteArray()
	len_bytes.resize(4)
	len_bytes.encode_u32(0, payload.size())
	header.append_array(len_bytes)
	var blob := PackedByteArray()
	blob.append_array(header)
	blob.append_array(payload)
	blob.append_array(sig_hex.to_utf8_buffer())
	return Marshalls.raw_to_base64(blob)
```




 #
[<<< Previous Objective (14 - Elf Stack)](OBJECTIVE%2014%20-%20Elf%20Stack.md)|.........................................................| [Next Objective (16 - Deactivate the Naughty-Nice List) >>>](OBJECTIVE%2016%20-%20Deactivate%20Frostbit%20Naughty-Nice%20List%20Publication.md)|
:-|--|-:
