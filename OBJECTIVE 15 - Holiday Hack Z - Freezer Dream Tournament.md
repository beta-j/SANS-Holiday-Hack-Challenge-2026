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


At this stage we have enough information to try to decode and manipulate a save file.  We can generate a sample game save by playing the game in tournament mode and then clicking on the 'Save Game' button in the app menu.  This generates a .hhz file which contains a base-64 encoded string (as expected from the function above) similar to the following:

```
SEhaAQElBAAAeJztWNtu4zYQ/ZVCz/bCduTEydv2tligBQL0ocEWC4IiRxJrilRJypcG+fcOScmmHTtpN1igRY3kQZ45PBzO5ejymFHDKAfCtHJCdUBaUFyoKrsrqbQwGvwgS1Jo1VlCmRMrOO8HRQsJ/BjgjABLDDRUqMB/hS7rjCa2a1ttHGmoWdrs7rfPx44/OsoNVS67m4wyRm1HJfmdsuUO4GoDttaS2/OQzqiD7REHm5YqDpw4jV7agN+ij7oUCilAQbMlgvdhpUbrqIMDe9gPOcz2MOLEK5Q/13GKE4BGH7pIqQ0DzEglGKGlA0MaYe1LK/CgiKLOQdO6JP0JtK2pheP6pX5Jt8iBJ8OEhfNld49PHmKsL49jNWk6iyEFJO7hTIcUwpLIUoqq3qdQYhVJuwJSYFQSyFqrna/fitXUYDx4JZAto5IWuAiMVXpdUCmzE8ghsD2asC1DfuwBcENySSeG8Pa4zmKxmTYxCVpZT+OZK4jgp127IpRgBbluCBWkNboUMmn60J++YUktfK4M0GUoduIx4M2nWy/CDLTaCh/JLuyw8qjhVYgmFHg4E+uMwVZLkNNRxqFEltOtrsBUW0ThdQ1UujqYBQOGaV36HGophfWhNCAB+mE+xXW2VL4PjP4T9mVu6Ibst55Ew7B/MPixQ7r3A903vySl95Fx4nc4TMmQrFavwXQtrvfo+KOnJxyKriwJNU0yDKcxx/M4oIRadVKdMftVSLJ9xX0mgCMQimNVYRHORaJg40hsVCwG70L3xlS8hBg2T3B6BYabVACeeYgPDQwthBQnzncGd+ag59CvnTjKmYF4pJ3UoMG3/TA+jtowgb0On/AeeoRiuvGdg4qEzeWdKHCP2RV24/zdBC/9/x7fYPi71vPofHQ1mo2miIgBxh47VNToQfXzeuyTEovjR+kkJox8GLQot8e+/gip+flY4jovtRrvdiqcNNyzMtmJSuBw4Fxaty20qbJ06rPPx8vwfriJDZOadze7v6O6g0a+KLv/AaXtI3gutfk/ltr57C1aOxTxDfr6U09xkdSLpO4ktfd/HU19XUunoxz//pVa+n+Subc9UM4SlQuC8+Uyd3iP+nKt+9FMkGcReS6CdxG8ry94L6jcRd4u8hbkLXnqfpO8fUx5LvJ2kbeLvB3KW/9OuxYqfg42neo/XtbCOm22PQv1b7hr5Un00k9itpq+o3yj8/kHeV3jeH+Ah3v96Vs2Xnz/qZ5+XPz6/va7H+4f7gl7+Hnqny48BycVDiZmhvvpxJ3R7rSjch+B63BbgZYYBseX6kGYdi4LiRh0Suow2PvPnkvYhjf6nN2Wt3C9GLO8mI9zWMB4wa5hDGxeFAvO8gkvMYJZzm/pgtHxTXGNMJbzMb1hbFzMJnwxvylzmDH/9o+9Z8OgTJ/+Ah1iCQ9mNzZiMmJhNDNjOWQyMWU5OWVlMzNjOWY0OTY0MGI0M2RhNmI5ZWQ1MWI3NDRiMDc1NWQ4MzkzNDgwYjVjZWUz
```

At this stage we can write a script to decode the save game, or use [CyberChef](https://gchq.github.io/CyberChef/) with the following recipe:

```
From_Base64('A-Za-z0-9+/=',true,true)
Drop_bytes(0,9,false)
Zlib_Inflate(0,0,'Adaptive',false,false)
JSON_Beautify('    ',false,true)
```

Effectively this recipe, decodes the string from base64 and drops the first 9 bytes of the string (corresponding to the header - "file-type + schema + length").  This leaves us with the compressed payload + signature.  We can use the 'to hex' function in CyberChef to see that the payload starts with `78 9c` which indicates that it is zlib-wrapped and which we can therefore decompress using 'ZLib Inflate', to get the following JSON output:

```json
{
    "arcade_continue_pending": false,
    "arcade_elf_bonus_active": false,
    "arcade_elf_bonus_enabled": false,
    "arcade_tries_remaining": 3,
    "astro_support_marks": [],
    "astro_support_quadrant": 0,
    "casual_jack_support_thresholds": 0,
    "casual_jack_support_turns_remaining": 0,
    "expanded_tournament": false,
    "final_enemy_ids": [],
    "final_enemy_states": [],
    "final_jack_entry_quadrant": 0,
    "final_jack_intro_pending": false,
    "final_jack_opening_force_magic_after_miss": false,
    "final_jack_opening_super_attempted": false,
    "final_jack_phase_active": false,
    "final_jack_player_start_state": {},
    "first_match_music_played": true,
    "is_final_fight": false,
    "last_pve_battle_won": false,
    "player_character_id": "alabastersnowball",
    "player_character_state": {
        "alabaster_cycle_reset_pending_ui": true,
        "alabaster_used_core_actions": {
            "charge": true
        },
        "arcade_use_random_ai_profile": false,
        "astro_mark_hit_streak": 0,
        "astro_mark_retreat_turns_remaining": 0,
        "astro_reposition_pending_mark_quadrant": 0,
        "can_use_super": true,
        "current_quadrant": 1,
        "defend_turns_remaining": 0,
        "energy": 10,
        "health": 0,
        "icecracker_collision_melee_bonus_turns_remaining": 0,
        "id": "alabastersnowball",
        "is_frozen": false,
        "max_energy": 100,
        "max_health": 100,
        "name": "Alabaster Snowball",
        "packed_snow_quadrant": 0,
        "pending_powerup": "",
        "powerup_health_debuff_armed": false,
        "powerup_health_debuff_pending": false,
        "powerup_invuln": false,
        "powerup_invuln_penalty": false,
        "powerup_invuln_penalty_armed": false,
        "powerup_invuln_penalty_trigger_pending": false,
        "powerup_next_charge_reduction": 0,
        "powerup_next_charge_reduction_armed": 0,
        "powerup_overdrive": false,
        "powerup_overdrive_vulnerability": false,
        "powerup_overdrive_vulnerability_armed": false,
        "powerup_overdrive_vulnerability_trigger_pending": false,
        "powerup_super_recharged": true,
        "recent_astro_retask_hits": [],
        "recent_astro_retasks": [],
        "recent_incoming_attacks": [
            {},
            {
                "3": 15
            },
            {},
            {}
        ],
        "recent_move_quadrants": [
            4,
            3,
            2,
            1
        ],
        "super_buff_active": false,
        "super_laser_armed_next_turn": false,
        "super_laser_mark_turns": {},
        "super_laser_marks": [],
        "super_laser_turns_remaining": 0
    },
    "pve_opponent_ids": [
        "luigi",
        "frostyborg",
        "icecracker"
    ],
    "pve_opponent_index": 0,
    "pve_opponent_states": [
        {
            "alabaster_cycle_reset_pending_ui": false,
            "alabaster_used_core_actions": {},
            "arcade_use_random_ai_profile": false,
            "astro_mark_hit_streak": 0,
            "astro_mark_retreat_turns_remaining": 0,
            "astro_reposition_pending_mark_quadrant": 0,
            "can_use_super": false,
            "current_quadrant": 4,
            "defend_turns_remaining": 0,
            "energy": 10,
            "health": 52,
            "icecracker_collision_melee_bonus_turns_remaining": 0,
            "id": "luigi",
            "is_frozen": false,
            "max_energy": 100,
            "max_health": 100,
            "name": "Luigi",
            "packed_snow_quadrant": 0,
            "pending_powerup": "",
            "powerup_health_debuff_armed": false,
            "powerup_health_debuff_pending": false,
            "powerup_invuln": false,
            "powerup_invuln_penalty": false,
            "powerup_invuln_penalty_armed": false,
            "powerup_invuln_penalty_trigger_pending": false,
            "powerup_next_charge_reduction": 0,
            "powerup_next_charge_reduction_armed": 0,
            "powerup_overdrive": false,
            "powerup_overdrive_vulnerability": false,
            "powerup_overdrive_vulnerability_armed": false,
            "powerup_overdrive_vulnerability_trigger_pending": false,
            "powerup_super_recharged": false,
            "recent_astro_retask_hits": [],
            "recent_astro_retasks": [],
            "recent_incoming_attacks": [
                {},
                {},
                {},
                {}
            ],
            "recent_move_quadrants": [
                1,
                4,
                4,
                1
            ],
            "super_buff_active": false,
            "super_laser_armed_next_turn": false,
            "super_laser_mark_turns": {},
            "super_laser_marks": [],
            "super_laser_turns_remaining": 0
        },
        {
            "alabaster_cycle_reset_pending_ui": false,
            "alabaster_used_core_actions": {},
            "arcade_use_random_ai_profile": false,
            "astro_mark_hit_streak": 0,
            "astro_mark_retreat_turns_remaining": 0,
            "astro_reposition_pending_mark_quadrant": 0,
            "can_use_super": true,
            "current_quadrant": 1,
            "defend_turns_remaining": 0,
            "energy": 20,
            "health": 100,
            "icecracker_collision_melee_bonus_turns_remaining": 0,
            "id": "frostyborg",
            "is_frozen": false,
            "max_energy": 100,
            "max_health": 100,
            "name": "Fr0sty8org",
            "packed_snow_quadrant": 0,
            "pending_powerup": "",
            "powerup_health_debuff_armed": false,
            "powerup_health_debuff_pending": false,
            "powerup_invuln": false,
            "powerup_invuln_penalty": false,
            "powerup_invuln_penalty_armed": false,
            "powerup_invuln_penalty_trigger_pending": false,
            "powerup_next_charge_reduction": 0,
            "powerup_next_charge_reduction_armed": 0,
            "powerup_overdrive": false,
            "powerup_overdrive_vulnerability": false,
            "powerup_overdrive_vulnerability_armed": false,
            "powerup_overdrive_vulnerability_trigger_pending": false,
            "powerup_super_recharged": false,
            "recent_astro_retask_hits": [],
            "recent_astro_retasks": [],
            "recent_incoming_attacks": [],
            "recent_move_quadrants": [],
            "super_buff_active": false,
            "super_laser_armed_next_turn": false,
            "super_laser_mark_turns": {},
            "super_laser_marks": [],
            "super_laser_turns_remaining": 0
        },
        {
            "alabaster_cycle_reset_pending_ui": false,
            "alabaster_used_core_actions": {},
            "arcade_use_random_ai_profile": false,
            "astro_mark_hit_streak": 0,
            "astro_mark_retreat_turns_remaining": 0,
            "astro_reposition_pending_mark_quadrant": 0,
            "can_use_super": true,
            "current_quadrant": 1,
            "defend_turns_remaining": 0,
            "energy": 20,
            "health": 100,
            "icecracker_collision_melee_bonus_turns_remaining": 0,
            "id": "icecracker",
            "is_frozen": false,
            "max_energy": 100,
            "max_health": 100,
            "name": "Icecracker",
            "packed_snow_quadrant": 0,
            "pending_powerup": "",
            "powerup_health_debuff_armed": false,
            "powerup_health_debuff_pending": false,
            "powerup_invuln": false,
            "powerup_invuln_penalty": false,
            "powerup_invuln_penalty_armed": false,
            "powerup_invuln_penalty_trigger_pending": false,
            "powerup_next_charge_reduction": 0,
            "powerup_next_charge_reduction_armed": 0,
            "powerup_overdrive": false,
            "powerup_overdrive_vulnerability": false,
            "powerup_overdrive_vulnerability_armed": false,
            "powerup_overdrive_vulnerability_trigger_pending": false,
            "powerup_super_recharged": false,
            "recent_astro_retask_hits": [],
            "recent_astro_retasks": [],
            "recent_incoming_attacks": [],
            "recent_move_quadrants": [],
            "super_buff_active": false,
            "super_laser_armed_next_turn": false,
            "super_laser_mark_turns": {},
            "super_laser_marks": [],
            "super_laser_turns_remaining": 0
        }
    ],
    "pve_wins": 0,
    "run_match_history": [],
    "save_owner_token": "v1.adxo45Gl6hcolGeXPoZBc-8DZh1I8WA9CEPXP_cXM1g",
    "saved_game_mode": "pve",
    "total_wins": 0,
    "tutorial_match_done": true,
    "tutorial_seen": false,
    "unlocked_character_keys": [
        "4c9f9e68-c4b5-4e8e-8c6e-ec5bb8dc40df",
        "24d9a8ca-7b65-4c4d-a7cc-b20d857f4e2c"
    ],
    "version": 1
}
```

<img width="1654" height="917" alt="Unfair Health Advantage" src="https://github.com/user-attachments/assets/52bc482f-4d70-4e43-a7c0-ae564ae9033c" />


 #
[<<< Previous Objective (14 - Elf Stack)](OBJECTIVE%2014%20-%20Elf%20Stack.md)|.........................................................| [Next Objective (16 - Deactivate the Naughty-Nice List) >>>](OBJECTIVE%2016%20-%20Deactivate%20Frostbit%20Naughty-Nice%20List%20Publication.md)|
:-|--|-:
