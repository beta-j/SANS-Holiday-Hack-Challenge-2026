# OBJECTIVE 16 - Holiday Portal #
| | |
|---|---|
| **Difficulty** | ❄️❄️❄️❄️ |
| **Category** | Game hacking — WebAssembly memory |
| **Tools** | `gdsdecomp`, browser dev-tools (WASM memory) |
| **Weakness (CWE)** | [CWE-602 — Client-Side Enforcement](https://cwe.mitre.org/data/definitions/602.html) · report finding [**NP-16**](PENTEST-REPORT.md#np-16) |
[Direct Link](https://portal.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Alabaster Snowball in the Passageway needs the rogue AI in the portal chambers put in its place. Clear the final chamber, with a friend or alone, to complete the expedition.

#

## HINTS: ##
<details>
  <summary>Hints provided for Objective 16</summary>
  
>-  A crystal sphere carries power to its matching catcher. Use portals to guide it past the obstacles and into the catcher rather than chasing it around the chamber. The powered machinery is your clue that it arrived.
>-  Bring a friend for the gentler expedition: create a room, share its code, and divide the work between portals and pressure plates. Both explorers must gather at each exit. A lone explorer will need a much less ordinary way through.
>-  The chamber has a maintenance console. The backtick key beneath Escape opens it; try `help`. Look closely at `ghost` and its warning about phase instability. The direct `fly` command is disabled.
>-  The spectral apparatus keeps its live settings in memory. Pick up the ready-to-run compiled Windows build from the [ReClass.NET_Next releases](https://github.com/chrisjd20/ReClass.NET_Next/releases); no compiling required. Cheat Engine is another memory scanner that can do the same work. This [field demonstration](https://github.com/user-attachments/assets/7e127715-32db-42e2-93b8-8060091a1314) shows the ReClass process. You need a memory scanner, not just the maintenance console.
>-  A browser runs many separate processes. Open its Browser Task Manager, find the tab running Holiday Portal, and note its process ID. Attach ReClass to the matching browser process; attaching to another window's process will send you hunting through the wrong workshop.
>-  Set `ghost` to a distinctive permitted reading and search for that reading as a Double (8 bytes). A four-byte Float scan won't identify this regulator correctly. If decimal matching is troublesome, use the scanner's approximate or rounded comparison option.
>-  Try `ghost 0.1` and run a First Scan for `0.1`. Change it to `ghost 0.25`, then run a Next Scan for `0.25`. Repeat with `ghost 0.35`. Narrow the existing results each time; the regulator's address must follow every change.
>-  A frost cube can hold a pressure plate while you explore. Match the numbered machinery, keep the moving platform powered, and let your partner handle the other end. If a door closes when you leave, it needs a dependable weight.
>-  In ReClass, use Set to current address on a matching result and interpret the row as a Double. Confirm it shows the current ghost reading, then change it in memory to 0.95. The console limits what it will accept, but the underlying regulator can cross into full phase instability.
>-  Portals cling to suitable ice surfaces, not stone. A long fall builds speed, and a linked portal can turn that speed into a leap across a gap. Sentry snowballs can take a portal shortcut too; choose their destination carefully.
>-  While phased, use WASD to travel, Space to rise, Ctrl to descend, and Shift for speed. Close the maintenance console so movement controls work. Return ghost to 0.0 when you want solid footing near an exit; the same address can be edited from your scanner.
>-  When a new chamber loads, the spectral apparatus may occupy a different memory address. If your old edit no longer changes the ghost reading, begin a fresh search and narrow it with distinct permitted values again. An address from the previous chamber isn't a permanent map.
>-  The chamber has a maintenance console. The backtick key beneath Escape opens it; try help. Look closely at ghost and its warning about phase instability. The direct fly command is disabled.

</details>

#  

## Attack chain at a glance
```mermaid
flowchart TD
    A[Decompile index.pck] --> B["Console caps ghost at 0.35<br/>controller acts on >0.72 each frame"]
    B --> C[Hook WebAssembly.instantiate<br/>→ capture memory]
    C --> D["Mark value via 'ghost 0.3337'<br/>find it in Float64 memory"]
    D --> E["Write >0.72 → fly/noclip ON"]
    E --> F[Fly to exit, g0 to land, walk through arch]
```

#

## PROCEDURE : ##

We are faced with another Godot 4.6.1 web game clearly intended to be a remake of the classic 'Portal' game by Valve.  After playing around at the game levels it quickly becomes evident that most chambers need two players to solve.  There are pressure plates that require one player to stand on in order to open a door that other player can walk through.  If you're playing the game alone - you're stuck!
Th game has a hidden maintenance console which can be accessed by pressing the back-tick (`) key.  Typing `help` gives us the available commands; `speed`, `jump`, `ghost`, `fly` and `toggle_char`.  Two of these stand out immmediately:
  - `ghost` _"Extreme ghost values may cause phase instability_
  - `fly` _"Direct fly control is visible, but disabled.  Phase instability is required"_ 


This help menu effectively tells us the key to solving this challenge.  It's quite clear that we need to activate fly mode and to do this we need to cause phase instability, which in turn can be cause by passing exceedingly large values to the `ghost` command.  If you try `ghost 0.9` you get an error saying: _ghost must be between 0.00 and 0.35_. So we need to figure out another way of passing values to `ghost`.

The game is built with the Godot engine and runs in the browser as WebAssembly. Its scripts are packed in a file called `index.pck`. I downloaded that file through the browser, unpacked it and decoded the scripts. Two of them tell the whole story:

```gdscript
# console_commands.gd: the console only checks the number you TYPE
const GHOST_MIN = 0.0
const GHOST_MAX = 0.35
if f < GHOST_MIN or f > GHOST_MAX: return error

# player_controller.gd: runs EVERY frame and doesn't care how the value got there
const GHOST_PHASE_THRESHOLD = 0.72
func _update_ghost_phase():
    var should_phase := ghost_value > GHOST_PHASE_THRESHOLD
    if should_phase != fly_mode:
        set_fly_mode(should_phase)   # turns off collision and gravity = noclip
```

This shows us that the limit to the value of `ghost` lives only in the console, but the value that actually matters lives in memory and is re-checked every frame.  If we change that number in memory to anything above 0.72, the player flies on the very next frame.

To gain access to the game's memory we can reload the game with a small hook that saves a reference to the memory as the game starts.  To achieve this I used a script generated by [Claude.ai ](https://claude.ai)(Opus 5.5) which I pasted directly in the console of Dev Tools:

```js
(async () => {
  window.stop();
  const html = await fetch(location.href).then(r => r.text());
  const hook = `<base href="${location.origin}/"><script>
(()=>{const grab=(r)=>{try{const inst=r.instance||r;for(const v of Object.values(inst.exports)){if(v instanceof WebAssembly.Memory){top.__wasmMem=v;console.log('[hook] wasm memory captured');}}}catch(e){}return r;};
const oi=WebAssembly.instantiate;WebAssembly.instantiate=function(...a){return oi.apply(this,a).then(grab);};
const os=WebAssembly.instantiateStreaming;if(os)WebAssembly.instantiateStreaming=function(...a){return os.apply(this,a).then(grab);};})();
<\/script>`;
  document.documentElement.innerHTML = '<body style="margin:0;background:#000"></body>';
  const f = document.createElement('iframe');
  f.allow = 'fullscreen; autoplay; pointer-lock';
  f.style.cssText = 'position:fixed;inset:0;width:100vw;height:100vh;border:0';
  f.srcdoc = html.replace(/<head[^>]*>/i, m => m + hook);
  document.body.appendChild(f);
})();
```

This code snippet loads the game again inside a frame, but first it wraps the browser function that starts WebAssembly (`WebAssembly.instantiate`).  When the game starts, our wrapper keeps a copy of the game's memory objects as `__wasmMem`, and Dev Tools can read and write to it.  The game builds its server address from the page's web address, so reloading it inside our frame, the page has no real web address (it's `about:srcdoc`) and the game can't work it out and throws a _"Failed to initiate connection to ws:///ws"_ error.  Luckily the game menu has an option that reads **Show Server URL (dev)** which allows us to manually enter the URL as `wss://portal.2026.holidayhackchallenge.com/ws`.

After updating the server URL, click on **Create Room** to start a new game.  Then go back to the dev tools and paste in the following snippet (also kindly generated by Claude.ai):

```js
window.__gi = null;
window.g = (v) => {
  const a = new Float64Array(window.__wasmMem.buffer);
  if (window.__gi === null || Math.abs(a[window.__gi] - 0.3337) > 1e-9 && a[window.__gi] !== window.__last) {
    window.__gi = a.findIndex(x => Math.abs(x - 0.3337) < 1e-9);
    if (window.__gi < 0) { window.__gi = null; return 'Run "ghost 0.3337" in the game console first'; }
  }
  a[window.__gi] = window.__last = v;
  return 'ghost_value = ' + v + (v > 0.72 ? ' (FLY ON)' : ' (fly off)');
};
```
Game memory is one huge block of bytes. Godot stores decimal numbers as doubles (8 bytes each), so we view the memory as a list of doubles (`Float64Array`).  We can't know where `ghost_value` lives, so we plant a marker: set `ghost` to an unusual number the console allows (`0.3337`), then search for that exact number. `0.3337` is unusual enough to turn up exactly once.  Once found, the helper remembers the position (`__gi`), and entering `g(0.9)` or `g(0)` in the console prompt writes straight into it.

Every level can now be completed by following this set of setps:
1. Start the level and bring up the maintenance console by hitting the back-tick key. Type in `ghost 0.3337`.
2. Press the back-tick key again to close the maintenance console and switch to Dev Tools.
3. Enter `g(0.9)` in the Dev Tools console prompt and the console should show `[Player] Fly mode ON (noclip)`.
4. Find your way to the exit arch (you can now fly, go through walls and are invulnerable to sentry turrets). Use **WASD** for the direction, **SPACE** to go up and **Ctrl** to go down.
5. When you find the exit arch, position your player so that you are hovering just above the ground in front of it and exit fly mode by typing `g(0)` in the console.  You can now walk through the arch to complete the level.

In one of the levels you will encounter a turret aimed at the exit  which will shoot you the moment you exit fly mode.  The easiest way to deal with this is to fly up to the top right corner of the room (when looking at the turret from above/behind it), grab the frost cube hidden up there and drop it onto the turret to disable it.


This challenge demonstrates the importance of enforcing limits where the value is used - not just where it's typed!   In our case, the console checked the input but the code that acted on the value didn't.  As a general rule, assume that anything on the client side can be changed - this includes game memory and WebAssembly.  Ideally the server should check that the player's movement is physically possible - not just where the player ends up.
This challenge also shows how left-over developer features can help attackers.  The game console, inline documentation in the code and the 'Server URL (dev)' box all significantly helped contribute to solving this challenge.



 #
[<<< Previous Objective (15 - Holiday Hack Z: Freezer Dream Tournament)](OBJECTIVE%2015%20-%20Holiday%20Hack%20Z%20-%20Freezer%20Dream%20Tournament.md)|.........................................................| [Next Objective (17 - 3D Printer) >>>](OBJECTIVE%2017%20-%203D%20Printer.md)|
:-|--|-:
