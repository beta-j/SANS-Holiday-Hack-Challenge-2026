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

At this point it makes sense to start looking inside `statemanagers.pck` whcih we can download directly from [https://hhz.2026.holidayhackchallenge.com/statemanagers.pck](https://hhz.2026.holidayhackchallenge.com/statemanagers.pck).  To get to the contens of the file we can use a Godot decompiler such as [gdsdecomp](https://github.com/GDRETools/gdsdecomp) which allows us to run a 'recovery' on the .pck file to extract all its component files and decompile any .gdc scripts.


```

    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
d-----        28/11/2026     11:25                .godot
d-----        28/11/2026     11:25                autoloads
d-----        28/11/2026     11:25                scenes
-a----        28/11/2026     11:25           1178 gdre_export.log
-a----        28/11/2026     11:25            211 icon.svg
-a----        28/11/2026     11:25             20 icon.svg.uid
-a----        28/11/2026     11:25            585 project.godot


PS C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack> dir -r


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
d-----        28/11/2026     11:25                .godot
d-----        28/11/2026     11:25                autoloads
d-----        28/11/2026     11:25                scenes
-a----        28/11/2026     11:25           1178 gdre_export.log
-a----        28/11/2026     11:25            211 icon.svg
-a----        28/11/2026     11:25             20 icon.svg.uid
-a----        28/11/2026     11:25            585 project.godot


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack\.godot


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
d-----        28/11/2026     11:25                editor
d-----        28/11/2026     11:25                exported
-a----        28/11/2026     11:25              8 global_script_class_cache.cfg
-a----        28/11/2026     11:25              0 scene_groups_cache.cfg
-a----        28/11/2026     11:25            218 uid_cache.bin


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack\.godot\editor


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
-a----        28/11/2026     11:25            602 filesystem_cache10
-a----        28/11/2026     11:25             42 project_metadata.cfg


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack\.godot\exported


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
d-----        28/11/2026     11:25                133200997


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack\.godot\exported\133200997


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
-a----        28/11/2026     11:25            599 export-3ad5c15c4f3250da0cc7c1af1770d85f-main.scn


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack\autoloads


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


    Directory: C:\Users\James Baldacchino\Desktop\HHZ Gamestate Pack\scenes


Mode                 LastWriteTime         Length Name
----                 -------------         ------ ----
-a----        28/11/2026     11:25             72 main.tscn
```


 #
[<<< Previous Objective (14 - Elf Stack)](OBJECTIVE%2014%20-%20Elf%20Stack.md)|.........................................................| [Next Objective (16 - Deactivate the Naughty-Nice List) >>>](OBJECTIVE%2016%20-%20Deactivate%20Frostbit%20Naughty-Nice%20List%20Publication.md)|
:-|--|-:
