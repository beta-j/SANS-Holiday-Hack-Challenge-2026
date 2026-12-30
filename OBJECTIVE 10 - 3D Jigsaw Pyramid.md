# OBJECTIVE 10 - 3D Jigsaw Pyramid #
| | |
|---|---|
| **Difficulty** | ❄️❄️ |
| **Category** | Web — game-logic / anti-cheat |
| **Tools** | Browser dev-tools |
| **Weakness (CWE)** | [CWE-807 — Reliance on Untrusted Inputs](https://cwe.mitre.org/data/definitions/807.html) · report finding [**NP-10**](PENTEST-REPORT.md#np-10) |
[Direct Link](https://jigsaw.2026.holidayhackchallenge.com/)


## OBJECTIVE : ##
>Eve Snowshoes in the Subterranean Chamber is building the pyramid's scale model, all nine layers of it. The last layer's timer isn't fair. Help finish it anyway.


#
## HINT: ##
<details>
  <summary>Hint provided for Objective 10</summary>
  
>-	If a timer looks impossible, it probably is, by design. Look at what happens after a level ends rather than trying to beat the countdown.

</details>

#  

## PROCEDURE : ##
This looks like an infernal version of minecraft, where you have to use keyboard controls to construct a pyramid in the correct order within a given timeframe.

Using Chrome DevTools, I inspected the game's JavaScript and discovered several interesting functions:
- `runSpeedrun()` – Starts a new game at the specified level.
- `autoBuildCurrentPyramid()` – Automatically places every block in its correct position.
- `checkWin()` – Verifies completion and submits the result.
- `postLevelResult()` – Sends the completion time and an HMAC-SHA256 signature to `/api/level-result`.
- The JavaScript also registered a custom browser event named `pyramid-speedrun`.

Initially i triggered the hidden `pyramid-speedrun` function from the console:
```javascript
window.dispatchEvent(new CustomEvent("pyramid-speedrun", {detail: { levels: 9 }}));
```
That successfully (and instantly) assembled all the blocks automatically.  However the browser popped up a window saying **cheating is not allowed**.  The completed level also triggered a `level-result` POST that looked something like this:
```
{"level":9,"elapsedMs":158027,"signature":"62e8c3440aa1696a571cbec869cf2a2489158a1232b046093247b0c4c52bc971"}
```
for which the server responds with: `{"message":"cheating is not allowed"}`.

This indicated that the server is simply waiting for the `level-result` POST to confirm that the level has been completed successfully, but it is also checking the value of `elapsedMs` to make sure that the player is not cheating.

A closer look at the code revealed that the game calculates the elapsed time using `Date.now()`:

```javascript
const elapsedMs = Math.max(0, Date.now() - gameStartMs);
```

This means that the game doesn't really calculate how much time a user spent playing it, but rather the **time elapsed since they started playing**.

At this point I used Chrome's Dev Tools to set a breakpoint in `game.js` where `runSpeedrun()` calls `autoBuildCurrentPyramid()`.  Then I triggered `pyramid-speedrun` for level 9 again as above and, since I was well overdue for my lunch anyway - i had a 20 minute break, before returning to the game and hitting F8 to resume its execution.  Just like that - the pyramid assembled itself instantly and server accepted the completion!

<img width="522" height="765" alt="image" src="https://github.com/user-attachments/assets/b5d79d08-da47-40c9-9177-1871fa273b61" />


Maybe I could have spent some time intercepting the HTTP POSTS and trying different values of `elapsedMs` in the payload.  But given two ways of solving something - I always opt for the simpler one! 😁


The base of the pyramid also has a really weird property - if you tilt the whole thing up and look underneath the pyramid, you can see **underneath.jpg** - creepy looking fellow!

<img width="882" height="820" alt="image" src="https://github.com/user-attachments/assets/bdcf2a68-f8a9-4671-b857-c13ed783d736" />


 #
[<<< Previous Objective (09 - Buffer Overflow)](OBJECTIVE%2009%20-%20Buffer%20Overflow.md)|.........................................................| [Next Objective (11 - 5n4ck3y) >>>](OBJECTIVE%2011%20-%205n4ck3y.md)|
:-|--|-:


