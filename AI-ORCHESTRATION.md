# AI Orchestration — How This Challenge Was Solved With AI

### SANS Holiday Hack Challenge 2026 — methodology, tooling, validation & human–AI collaboration

> [!NOTE]
> **Please verify the model attributions below.** I've pre-filled the per-objective table
> from what each write-up states and from which objectives were drafted with Claude; correct
> any model names (e.g. the ChatGPT-vs-Claude and Opus-version details) and add or remove
> rows where my recollection is wrong. Everything else is written in my own voice for me to edit.

---

## 1. Philosophy

I treated AI as a **force-multiplier, not an autopilot**. The pattern I settled into — and the one I think is worth presenting — is simple: **I stayed on the live target and made every decision; the AI did the mechanical heavy lifting and the code.** I drove the browsers, consoles, games and hardware benches myself, decided which attack surface actually mattered, and ran every command and payload with my own hands. The AI decoded formats, read decompiled code, wrote throwaway scripts and solvers, and reasoned about protocols faster than I could by hand.

The second principle was **never trust AI output on faith**. Every AI-produced script or claim was checked against a primary source — the decompiled code, the raw network traffic, the GDB register state, or the server's own response — before I relied on it. Where the AI was wrong or a shortcut failed, that failure is documented below, because how the mistakes were caught is the part that matters.

This was an **authorised** engagement (the Holiday Hack Challenge rules explicitly permit this testing). I kept the AI assistants scoped to the challenge material and never let them act autonomously against the targets.

---

## 2. Tooling

**AI assistants**
- **ChatGPT** — early-objective scripting (the rhythm-game bot, a directory-polling loop).
- **Claude (Opus 4.8 and Opus 5.5)** — the harder reverse-engineering and exploitation objectives (Conway/Game-of-Ice guidance, the save-file encoder, the WebAssembly memory hook, and the FrostLink chain), and the drafting of this report set.

**Conventional tooling** (the AI did not replace these — it helped me use them): Audacity + a DTMF decoder (Obj 5), CyberChef (Obj 13, 15), Ghidra (Obj 8), pwntools (Obj 9), the `gdsdecomp` Godot decompiler (Obj 15, 16), ReClass.NET (Obj 16), Wireshark (Obj 17), `nmap` / `qrencode` (Obj 19), and `squashfs-tools` / `openssl` (Obj 20).

---

## 3. Division of Labour

| I did (human) | The AI did |
|---|---|
| All live interaction: browsers, dev-tools consoles, SSH, flashing firmware, playing the games | Wrote self-contained scripts (bots, encoders, solvers, firmware builders) |
| The physical hardware mini-games (SOIC-8 clip orientation, voltage) | Interpreted decompiled code, `strings` output and protocol formats |
| Strategy: which surface to attack, when a path was a dead end | Reasoned about offsets, checksums, and De Bruijn patterns |
| Final judgement and all validation against primary sources | Drafted and structured the write-ups and this report |
| Running every command and pasting raw output back for the next step | Turned that raw output into the next concrete step |

---

## 4. Validation — How I Checked the AI

This is the part I care about most. In every case the AI's work was confirmed against something the AI could not fake:

- **Server acknowledgement as ground truth.** For the Holiday Hack Hero bot and the Jigsaw timer, I didn't trust the on-screen result — I confirmed the actual `complete-challenge` / `level-result` server responses in the Network tab.
- **The server's own records, not the UI.** In Santa's Game of Ice, the win screen is meaningless; the exploit was only "real" when the **server recorded the Gold-on-Silver integrity contradiction** in its own activity log. That mismatch — produced by the server, not by me — was the proof.
- **Decompiled code before trusting an approach.** For Holiday Portal and Holiday Hack Z, I extracted and read the game's own `.pck` scripts to confirm the client/server split *before* trusting any memory-edit or key-recovery idea the AI proposed.
- **Explicit sanity-checks in the tooling.** The AI-written FrostLink router builder included an assertion step that re-parsed the forged image and re-verified the CRC32 *before* I flashed it — catching a bad build on the bench instead of on the device.
- **Register/debugger state.** For the buffer overflow, the offset the AI reasoned about was confirmed against the actual EIP value in GDB (`cyclic_find`), not assumed.
- **Stage-by-stage event trails.** The FrostLink Sabotage finale was validated by the server's recorded event sequence (`release_candidate_imported → … → constellation_emergency_stop → mission_result_transmitted`); each stage had to log before I moved on.

---

## 5. Failure Handling & Dead Ends

The honest record of what *didn't* work first time — and how I noticed:

- **Naive cheats got caught (Hero).** My first instinct was to edit score/state in memory. The server's timing telemetry detected that the notes were never hit in their windows. The AI and I pivoted to a bot that hit the *real* notes on time — defeating the check by satisfying it, not bypassing it.
- **Anti-cheat caught the instant win (Jigsaw).** Auto-building the pyramid instantly was rejected as cheating. Reading the code showed the timer was a client-relative `Date.now() - start`, so I paused execution at a breakpoint for ~20 minutes and let the client report a believable duration.
- **No shortcut past the credential chain (3D Printer).** I tried hitting `/api/abort` directly and forging `X-Forwarded-For` / `Forwarded` headers. The server checked the *real* source IP and returned `403`. I abandoned the shortcut and went through the intended authenticated path — a reminder that a correctly-implemented control forces you the long way round.
- **A false lead mistaken for a bug (Finale).** Reusing an idempotency key on the Mission Control API silently returned success-looking responses, which I first misread as a solver bug; it was actually the API treating a replay as a no-op (itself a finding).
- **Avoided a rabbit hole (Game of Ice).** The Ice Field is literally Conway's Game of Life and could have eaten hours. Recognising it as a *red herring* for the real web/API authorisation flaw — with the AI helping confirm the Conway solutions quickly — kept the effort on the actual vulnerability.

---

## 6. Prompting Approach — What Worked

- **Ground the model in the real artifact.** I pasted the actual client JavaScript, the decompiled `.gd` scripts, the `strings`/hex output or the captured grids — not a description. The quality of the AI's help scaled directly with how much primary material I gave it.
- **Ask for small, self-contained scripts** I could read and run myself, rather than large opaque tooling.
- **Keep a human in the loop every step.** I ran each command and pasted the raw output back; the AI interpreted it and proposed the next single step. That tight loop caught errors early and kept me in control of the live target.
- **Use AI for the tedious and the mechanical** (decoding HID keystrokes, reasoning about a `jmp esp` gadget offset, writing a backtracking CSP solver for the routing puzzle) and keep human judgement for strategy and anything touching the live system.

---

## 7. Per-Objective AI Contribution

> Model names marked **[verify]** are my (the drafting assistant's) inference from the write-ups and the `claude/` drafts — please confirm or correct.

| Obj | AI assistance | Human-led | Validated by |
|-----|---------------|-----------|--------------|
| 02 SQL Injection | — (manual) | Full solve | Flag returned |
| 05 DTMF | — (manual, Audacity + decoder) | Full solve | PIN accepted |
| 06 SARIF | — (manual code review) | Full solve | Scan cleared |
| 07 Holiday Hack Hero | ChatGPT — on-time bot script | Live play, DevTools | `complete-challenge` server response |
| 08 Reversing Intro | — (Ghidra, guided) | Full solve | Platform steps |
| 09 Buffer Overflow | — (pwntools, guided) | Full solve | GDB EIP / shell |
| 10 3D Jigsaw Pyramid | — (manual breakpoint) | Full solve | `level-result` accepted |
| 11 5n4ck3y | — (manual) | Full solve | Vault unlocked |
| 12 Race Condition | ChatGPT — directory-polling loop | Exploit design & run | Secret word returned |
| 13 Cold Trail | — (SOC console) | Full investigation | Case closed |
| 14 Santa's Game of Ice | Claude Opus **[verify]** — Conway solutions + guidance | BOLA exploit, resend requests | Server integrity-mismatch record |
| 15 Holiday Hack Z | Claude Opus 4.8 — `encode_hhz.py` encoder | Decompile, key recovery, play | Forged save accepted |
| 16 Holiday Portal | Claude Opus 5.5 — WASM memory hook + helper | Decompile, live memory edit | In-game "Fly mode ON" + level clears |
| 17 3D Printer | Claude **[verify]** — HID & G-code interpretation | Live solve, Emergency Stop | "CLUSTER HALTED" confirmation |
| 18 Kubernetes | Claude **[verify]** — RBAC/impersonation reasoning | Live command injection | Flag + admin password decoded |
| 19 Prishing | Claude **[verify]** — device-code flow + scripts | Pivot, scan, print, token capture | Mailbox flag |
| 20 FrostLink Router | Claude **[verify]** — `analyze.py` / `build_fw.py` | Flash, SSH, read feed | Re-parse/CRC assertion + flag |
| 21 FrostLink Sabotage | Claude **[verify]** — in-browser git client, CSP solver | Full chain, live interaction | Server event trail → emergency stop |

---

## 8. A Note on This Report Set

The companion customer-style report (`PENTEST-REPORT.md`) and this document were themselves assembled with Claude, which read my raw write-ups and restated them in a findings/CVSS/CWE/ATT&CK format while I directed scope, corrected the technical detail, and verified the mappings. The same principle applied: the AI drafted, I checked and owned the result. I think that end-to-end loop — AI-assisted solving *and* AI-assisted reporting, with a human validating both — is a fair picture of how security work is actually starting to be done.

---

*Companion to the SANS Holiday Hack Challenge 2026 objective walkthroughs and `PENTEST-REPORT.md`.*
