# OBJECTIVE 7 - Holiday Hack Hero #
| | |
|---|---|
| **Difficulty** | ❄️❄️ |
| **Category** | Web — game-logic / anti-automation |
| **Tools** | Browser dev-tools, ChatGPT (bot script) |
| **Weakness (CWE)** | [CWE-602 — Client-Side Enforcement](https://cwe.mitre.org/data/definitions/602.html) · report finding [**NP-07**](PENTEST-REPORT.md#np-07) |
[Direct Link](https://hero.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Noel Boetie on the Castle Approach needs the Holiday Hack Hero finale cleared before the festival. The hardest song is charted faster than any elf can play.



#
## HINTS: ##
<details>
  <summary>Hints provided for Objective 7</summary>
>-	When a job is too fast for human hands, ask what else in your browser can press buttons. The page is more than what's drawn on screen.
>- Your browser's developer tools show what the game keeps in memory and what it reports when a song ends. Anything the game can do, you can do too.
>- The game may care when each note arrives, not just whether it does. A performance that's impossibly perfect can look just as wrong as a sloppy one.
>





</details>

#  

## PROCEDURE : ##

We are presented with Holiday Hero - a 'Guitar Hero' style rhythm game with an insanely difficult Expert Mode.  The game is built using the Phaser JavaScript framework and the objective is to hit notes in the correct lanes and at the correct times.

By going to Chrome's developer tools I could have a closer look at the game's JavaScript files, particularly `game.js`, `game-common.js` and `beatmanps.js`, from here I was able to get the following information:
- Expert mode contains **402 notes** and requires *at least* **95% accuracy**.
- The active game scene is accessible through `game.scene.getScene('GameScene').
- Each note contains its scheduled hit time (`t`) and lane (`l`).
- The `onKeyPress()` function handles note detection and scoring.
- Phaser emits an update event on every game frame.

My first approach was to try and modify the values of the `gameConfig` and `gameState` variables in `game-common.js` but although I was able to get insanely high scores and a perfect score rating at the end of the game, the app was smarter than that and detected that I had not been hitting each note in its time-window.  On further inspection of the network tab in Dev Tools I could see that the game sends periodic score updates that include hit counts, score, max combo and elapsed gameplay time.  So the best approach is to create a bot that runs in the console and hits the actual notes on time.

At this point I shared the JavaScript files with ChatGPT and asked it to create the bot script for me and it came up with the following:

```javascript
(() => {
    const scene = game.scene.getScene('GameScene');

    scene.events.on('update', () => {
        if (!gameState.isPlaying) return;

        const elapsed = scene.time.now - gameState.startTime;

        for (const note of [...scene.notes]) {
            if (!note.active || note.getData('hit')) continue;

            const target = note.getData('t') - scene.audioOffset;

            if (Math.abs(elapsed - target) <= 25) {
                scene.onKeyPress(note.getData('l'));
            }
        }
    });
})();
```

The script registers a callback with Phaser's update event, allowing it to execute every frame.  It calculates the elapsed time since the song started playing, iterates through the active notes and compares each note's scheduled hit time against the current game time.  when a note is within 25ms of its ideal hit time, the script calls `onKeyPress()` with the corresponding lane, giving the player a perfect hit :)

All I needed to do now was start the game in expert mode, wait for the music to start playing and paste the script above into the console window and just lean back and watch the bot get a perfect score on my behalf.

When the game completed I got a success message and in the Dev Tools network tab I could see the `complete-challenge` POST request with the following payload:

```json
{
{session_id: "219eb8fe-478a-45d4-868c-86187f3d3072", song: "winter_oveland_hard", accuracy: 100,…}
accuracy: 100
  hits: {perfect: 402, great: 0, good: 0, miss: 0}
    good: 0
    great: 0
    miss: 0
    perfect: 402
  resource_id: "a111a58c-1b02-4225-b99e-2c9bce83f819"
  score: 45000
  session_id: "219eb8fe-478a-45d4-868c-86187f3d3072"
  song: "winter_oveland_hard"
  total_notes: 402
}
```

The server returned the following response indicating a successful run:
```json
{
    "accuracy": 100.0,
    "challenge_completed": true,
    "duration": 82.2,
    "leaderboard": {
        "is_new_high": true,
        "rank": 117,
        "score": 45000,
        "total_players": 340
    },
    "message": "Challenge completed. Great work!",
    "success": true
}
```



<img width="724" height="683" alt="image" src="https://github.com/user-attachments/assets/79354575-25bc-46b8-bc5d-a7c7942265da" />



#
[<<< Previous Objective (06 - SARIF)](OBJECTIVE%2006%20-%20SARIF.md)|.........................................................| [Next Objective (08 - Reversing Introduction) >>>](OBJECTIVE%2008%20-%20%20Reversing%20Introduction.md)|
:-|--|-:

