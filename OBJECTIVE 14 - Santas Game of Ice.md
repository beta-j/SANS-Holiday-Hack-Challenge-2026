# OBJECTIVE 14 - Santa's Game of Ice #
| | |
|---|---|
| **Difficulty** | ❄️❄️❄️ |
| **Category** | Web — broken object-level authorisation |
| **Tools** | Browser dev-tools, Claude (Opus — _verify version_) |
| **Weakness (CWE)** | [CWE-639 — BOLA](https://cwe.mitre.org/data/definitions/639.html) · report finding [**NP-14**](PENTEST-REPORT.md#np-14) |
[Direct Link](https://santas-ice.2026.holidayhackchallenge.com/)

## OBJECTIVE : ##
>Chimney Scissorsticks, in front of the pyramid, needs the Toyshop door cleared in Santa's Game of Ice, and has questions about the judges' records while you're at it.

#

## HINTS: ##
<details>
  <summary>Hints provided for Objective 14</summary>
  <details>
    <summary>Ice Field</summary>
    
> - Each position’s next state depends on its eight neighbours—including diagonals—from the same earlier field.
> - All four entrance Ice Blocks are stable and cannot be changed directly. Use Winter Magic to trigger a reaction that disrupts them.
> - A Settled Ice Field does not change under another Frost Pulse. Shape moving reactions toward compact, motionless forms.
> - For the entrance assignment, first seek any independent completion. Retain it, then replay and refine the Winter Magic Changes.
  </details>
  <details>
    <summary>Workshop</summary>

>- Complete and retain at least two attempts with different earned efficiencies.
>- Activity is the Workshop server’s history of what each attempt actually did. Compare it with the efficiency claimed in Official Records.
>- Recheck Official Record asks the server for a fresh decision, so an earlier record or expired decision never forces you to recreate an attempt.
>- Observe normal browser/server interactions during a recheck. Consider which facts carry result authority and which identify the completed target attempt. A display-only change never counts.
  </details>

  <details>
  <summary>General</summary>

>-  What your screen shows and what the Workshop records aren't always the same thing. Keep an eye on both.
>- Records can be re-checked after the fact. Think about everything that happens between a performance and its final entry, and which parts of that trip you control.
>- An intercepting proxy shows every request the game makes along the way. Attempts, activity, and official records may not all tell the same story.
  </details>

</details>

#  
## Attack chain at a glance

```mermaid
flowchart TD
    A[Complete two attempts:<br/>Gold + Silver] --> B["POST /qualify on Gold<br/>→ signed grade proof"]
    B --> C{Proof carries grade<br/>but NOT attempt ID}
    C --> D["POST /official-record on Silver<br/>with the Gold proof"]
    D --> E[Server pins target to URL<br/>→ Gold written onto Silver]
```

#

## PROCEDURE : ##

<details>
  <summary>Santa's Game of Ice - How to Play</summary>

  >In Santa’s Game of Ice, each assignment begins with a wintry pond containing a different formation of Ice Blocks in an Unsettled state.
>
>Ice Blocks on an Unsettled Ice Field quiver with movement. Sending a Frost Pulse advances the entire Ice Field by one step, during which Ice Blocks may remain, form, or melt.
>
>Using Winter Magic, you may propose one reversible change inside the marked Winter Magic Reach: melt an existing Ice Block by selecting it, or freeze eligible open water into a new Ice Block.
>
>To apply the proposal, select **Apply Winter Magic & Send Frost Pulse**. The proposed change is committed as part of that Frost Pulse and uses one Winter Magic Change. A proposal is committed only if it would affect the next Frost Pulse; otherwise, it is refused and no Winter Magic Change is used.
>
>You may also select **Send Frost Pulse** without proposing any Winter Magic.
>
>For both the training assignment, **Relight the Toyshop**, and the primary assignment, **Clear the Toyshop Entrance**, you may commit up to five Winter Magic Changes. Each assignment has its own Frost Pulse limit, shown in its objective and status areas.
</details> 
<details>
  <summary>Logbook</summary>

  > The Workshop Logbook preserves your assignment work and separates what actually happened from what the Workshop officially recorded.
  >
  > **Attempts & Activity** shows each saved attempt and what it did and earned, including its Winter Magic Changes, Frost Pulses, completion result, and efficiency.
  >
  > **Official Records** shows the results the Workshop officially recorded for completed Clear the Toyshop Entrance attempts.
  > **Build a Comparison** places a completed attempt’s Activity beside the Official Record that identifies it. Building a comparison does not change the attempt, its Activity, or the Official Record.
  >
  > The **Workshop Integrity Objective** asks whether completed work that earned Silver Star efficiency can be officially recorded as Gold. Only a record accepted by the Workshop counts; changing only what the page displays does not.
  >
  >Opening the Logbook or building a comparison does not send a Frost Pulse, use a Winter Magic Change, or alter any assignment work.
</details>
<details>
  <summary>Official Records</summary>

  > After completing **Clear the Toyshop Entrance**, select **Add to Official Records** to ask the Workshop to record the current completed attempt and its earned efficiency.
>
> After an Official Record exists, **Recheck Official Record** asks the Workshop to verify that record again. Rechecking does not replay the Ice Field work or change its Activity.
>
>Use **Attempts & Activity, Official Records**, and **Build a Comparison** together to determine whether the Workshop’s record agrees with what the identified attempt actually earned.
</details>
<details>
  <summary>Ice Rules</summary>
  
  >- Open water freezes with exactly three nearby Ice Blocks.
  >- An Ice Block remains with two or three nearby Ice Blocks; otherwise, it melts.
  >- Every position uses its eight neighbors from the same earlier Ice Field, so all changes occur simultaneously.
  >- The Ice Field has fixed edges. Positions beyond the visible 16 × 13 field never wrap around to the opposite side.
</details>
<details>
  <summary>Terms</summary>
  
  >#### Add to Official Records ####
>For **Clear the Toyshop Entrance** only, asks the Workshop to add the current completed attempt and its earned efficiency to Official Records. After a record exists, this action is replaced by **Recheck Official Record**.
>
>#### Attempt #####
>One run of an assignment beginning from its original Ice Field. Starting a new attempt does not remove earlier attempts preserved in the Logbook.
>
>#### Attempts & Activity ####
>The Logbook view containing saved attempts and their accepted histories. Activity describes what an attempt actually did and earned, including its Winter Magic Changes, Frost Pulses, completion result, and efficiency when applicable.
>
>#### Build a Comparison ####
>Places a completed attempt’s Activity beside the Official Record that identifies it so the two results can be compared. Building a comparison changes neither one.
>
>#### Efficiency ####
>The Gold or Silver rating earned by completed Clear the Toyshop Entrance work according to the number of committed Winter Magic Changes. Training is ungraded.
>
> #### Frost Pulse ####
>Advances the entire Ice Field by one step. A Frost Pulse may be sent without Winter Magic. When a pending proposal is applied with Apply Winter Magic & Send Frost Pulse, that change is committed as part of the same action. Frost Pulses and Winter Magic Changes have separate limits.
>
>#### Ice Block ####
>A frozen space within the Ice Field.
>
>#### Ice Field ####
>The entire pond, including every space containing either an Ice Block or open water.
>
> #### Official Records ####
>The results the Workshop has officially accepted for completed Clear the Toyshop Entrance attempts. They are displayed separately from Activity so the recorded result can be compared with what the identified attempt actually earned.
>
>#### Recheck Official Record ####
>Asks the Workshop to verify an existing Official Record again. Rechecking does not replay the assignment or change its Activity.
>
>#### Record Training Completion ####
>Records successful completion of Relight the Toyshop and unlocks Clear the Toyshop Entrance. Training Completion is ungraded and separate from Official Records.
>
>#### Run Remaining Frost Pulses ####
>Sends ordinary Frost Pulses without Winter Magic, one at a time. Any pending Winter Magic proposal must first be committed or cancelled. The sequence stops when the Ice >Field becomes Settled, the current Ice Field work is complete, the final permitted Frost Pulse is reached, or you select **Stop After Current Pulse**.
>
>#### Settled Ice Field ####
>An Ice Field where another Frost Pulse, with no new Winter Magic pending, would leave the Ice Field unchanged. Until then, the Ice Field is Unsettled, and the assignment status identifies whichever state currently applies.
>
>#### Start New Attempt ####
>Begins a fresh attempt from the assignment’s original Ice Field. Earlier attempts and their Activity remain preserved in the Logbook.
>
>#### Stop After Current Pulse ####
>Stops a sequence started with Run Remaining Frost Pulses after any current Frost Pulse has finished.
>
>#### Toyshop Glow ####
>For the Relight the Toyshop training assignment only, this is the protected part of the Ice Field linked to the four Toyshop lights. Winter Magic cannot be proposed there directly; shifting ice must affect it from outside.
>
>#### Winter Magic ####
>Selecting an eligible space proposes a reversible change: melt an Ice Block into water or freeze open water into an Ice Block. Select the same space again to cancel the proposal, or select another eligible space to move it.
>
>#### Winter Magic Change ####
>A proposed use of Winter Magic that is accepted and committed when its Frost Pulse is sent. A pending proposal spends nothing; only an accepted, committed change counts against the Winter Magic limit.
>
>#### Winter Magic Reach ####
>The marked part of the Ice Field where you may propose Winter Magic Changes. Their effects may evolve beyond it.
>
> #### Workshop Integrity ####
>The comparison between an attempt’s Activity and the corresponding claim in Official Records. It shows whether the Workshop’s official record agrees with what that attempt actually earned.
</details>

This objective has two layers. The Ice Field is literally Conway's Game of Life which is solvable, but a red herring for the real objective. The actual challenge is a web/API authorization flaw: the signed "grade proof" the server issues on completion attests what grade but not which attempt earned it. A genuine Gold proof can therefore be stapled onto a different attempt that only earned Silver, producing an Official Record that contradicts the server's own activity history.  Rather than spending hours researching Conway's game of life or randomly trying solutions, I leaned very heavily on Anthropic Claude (Opus 4.8) to come up with the solutions.  I shared the starting grids from the `overview` network request in dev tools and it was able to guide me through the training round and obtaining silver and gold medals.

For each of the listed solutions the field that the user can manipulate is a 5x5 field with x ranging from 3 to 7 and y ranging from 4 to 8.  So the cell int eh top left corner is addressed by `(3,4)` and the one in the bottom right corner is `(7,8)`.

#### Training Round - Relight the Toyshop ###

The solution to the training round is as follows:
1.	Freeze water at cell `(3,4)`
2.	Melt ice at `(7,8)`
3.	Melt ice at `(7,8)`
4. 	Run remaining frost pulses

#### Clear the Toyshop Entrance - GOLD STAR Solution ###

1. Send Frost Pulse without making changes
2. Freeze water at `(6,5)`
3. Freeze water at `(6,8)`
4. Send Pulse without changes.
5. Melt ice at `(4,4)`
6. Run remaining frost pulses

<img width="378" height="245" alt="Gold Star" src="https://github.com/user-attachments/assets/66be93db-2a77-44b4-932c-91f75ee82442" />


#### Clear the Toyshop Entrance - SILVER STAR Solution ###

1. Send Frost Pulse without making changes
2.	Melt ice at `(3,8)`
3.	Melt ice at `(4,6)`
4.	Send Frost Pulse without making changes
5.	Send Frost Pulse without making changes
6.	Freeze water at `(5,8)`
7.	Send Frost Pulse without making changes
8.	Send Frost Pulse without making changes
9.	Send Frost Pulse without making changes
10.	Send Frost Pulse without making changes
11.	Melt ice at `(7,7)`
12.	Freeze water at `(5,6)`
13.	Run remaining frost pulses

<img width="1568" height="697" alt="Silver Star" src="https://github.com/user-attachments/assets/41c49322-ca44-43a8-841f-07f26a020c55" />


#### Exploit the Vulnerability ####

Every board action is server-authoritative - the client only sends `{"revision": N}` (plain pulse) or `{"revision": N, "edit": {x,y,alive}}` (Winter Magic); the server computes the board and `board_hash`. So the board state cannot be forged. The weakness is in the **Official Records** flow, which uses two calls:
- `POST /api/attempts/{id}/qualify` → grades the attempt and returns a signed `proof` token.
- `POST /api/attempts/{id}/official-record` with `{"revision": N, "proof": "<token>"}` → records the grade.

The `proof` is a Flask-style HMAC-signed token which can easily be decoded. I used this [Flask Session Cookie Decoder](https://www.kirsle.net/wizards/flask-session.cgi) to get the following:

```json
{
    "assignment": "clear-the-toyshop-entrance",
    "expires_at": 1795540341,
    "fixture_version": "toyshop-entrance-field-v1",
    "grade": "Gold",
    "nonce": "1cc4166d14ac478e957d00385f7abafb",
    "objective_outcome": {
        "assignment_objective_met": true,
        "field_settled": true
    },
    "player_id": "28acf17090234d0bb6ba49a9db9ed845",
    "purpose": "official-record-grade",
    "ruleset": "finite-b3-s23-v1"
}
```

The signed proof carries the `grade` and the player, but **no attempt ID and no revision**. The target attempt is identified separately, by the URL path and the body's `revision`. The two are never cross-bound. This is a confused-deputy / broken-object-level-authorization (BOLA) flaw: a capability token is trusted for an object it was never scoped to. Hint #4 states it plainly — _"which facts carry result authority and which identify the completed target attempt."_

To exploit this vulnerability we need to have two completed attempts with different grades (as per hint #1).  In my case, Attempt 2 = Gold, Attempt 3 = Silver (left recordless).

First resend the standalone `qualify` call against the Gold attempt: `POST /api/attempts/<gold-attempt>/qualify` → body `{"revision":19}` then copy `proof` from the response. (_Do not use the UI "Recheck" button to get it — that fires `qualify` together with an `official-record` that would consume the proof first._)

Next, forge the record onto the Silver attempt by resending `official-record` at the recordless Silver attempt with the Gold proof: `POST /api/attempts/<silver-attempt>/official-record` → body `{"revision":22,"proof":"<gold proof>"}`.

Both of these two actions can be performed in the networks tab of Dev-Tools in Chrome by right-clicking the appropriate network requests and selecting 'Edit and resend as fetch' option.

If done correctly, the server verifies the Gold proof (i.e. valid signature, right player/assignment/purpose, unexpired), pins the target to the URL's Silver attempt, and writes `grade: Gold` onto Silver work.

The Server responds with the message: **"An Official Record now shows a Gold star for work that earned a Silver star… Challenge complete."** and the following json:
```json
"integrity": { "event_type": "official_record_grade_history_mismatch",
  "evidence": { "history_grade": "Silver", "official_grade": "Gold",
                "target_attempt_id": "82db13e6..." } },
"official_record": { "grade": "Gold", "target_attempt_id": "82db13e6..." },
"workshop_integrity_status": "Workshop Integrity contradiction recorded",
"completion": { "outcome": "challenge completely solved" }
```

<img width="339" height="615" alt="Challenge complete" src="https://github.com/user-attachments/assets/a3c3a5bf-0e7d-4097-8ae6-f54bf1813849" />
<img width="871" height="381" alt="record evidence" src="https://github.com/user-attachments/assets/e0eeaf07-cb0e-4a3e-9835-e3c729cc2a12" />


 #
[<<< Previous Objective (13 - Cold Trail)](OBJECTIVE%2013%20-%20Cold%20Trail.md)|.........................................................| [Next Objective (15 - Holiday Hack Z: Freezer Dream Tournament) >>>](OBJECTIVE%2015%20-%20Holiday%20Hack%20Z%20-%20Freezer%20Dream%20Tournament.md)|
:-|--|-:


