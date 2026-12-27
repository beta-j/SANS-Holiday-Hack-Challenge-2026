# OBJECTIVE 21 - FrostLink Sabotage

Difficulty: ❄️❄️❄️❄️❄️

## OBJECTIVE
> Angel Candysalt: Jack is about to launch the FrostLink constellation on Christmas Eve. Reach Mission Control and hold the emergency stop before the countdown finishes.

## HINTS: ##
<details>
  <summary>Hints provided for Objective 21</summary>

>- One stray parenthesis may make the authentication relay complain more honestly than it intended. Study the filter it reveals, then see whether you can balance the expression while making an existing employee match.
>- FrostGuard treats the complete five-letter diagnostic marker as routine. Read the packet-end checks closely and ask what changes when winter loses its final letter. Follow that branch's return value to the status counter that notices it.
>- A red denial banner does not necessarily mean the badge printer stayed idle. Check what the browser received, unwrap its URL-safe packaging, and let the hidden service cards tell you where an operator may travel.
>- After the candidate is accepted, compare FrostGuard's abort counter and network attachment with your earlier snapshot. The watchdog needs several new aborts close together before the wall comes down.
>- When the circuit locks, arm the guarded controls in their displayed order. Then hold the emergency stop until its authorization completes.
>- Archived credentials usually belong on the naughty list. Look for the current operations record instead. Once inside FrostForge, the policy notes and Release Relay's live inventory provide two halves of the same winter mystery.
>- The public shelf is not the whole workshop. A catalog-migration note names the beginning of a legacy document range. Try that old record address directly, then look nearby for an employee identity and some unusually specific routing language.
>- The firmware already sends several well-formed telemetry frames. Compare the tag's declared length with the bytes each frame carries. Keep the frame envelope intact while testing the shorter FrostGuard path.
>- Start at the board's edges, where a trace cannot cross the insulation. Match neighboring connections and work toward the central controller until every pad is powered.
>- The program-array entry for filesystem audit holds a little-endian program ID. Resolve the live target and compare it with the approved pinned program in the operations baseline. Restore the expected guard to its slot.
>- Inspect the successful run for your fresh branch and the bundle it uploaded. Release Relay expects the identity from that very run. An earlier token belongs to an earlier build.
>- The protected branch is closed, but a signed branch name becomes part of the build identity. The policy notes warn that the verifier may treat that identity as a text pattern. Look closely at where the trusted name ends.
>- TrollOps chooses a desk according to what it retrieves, and the Employee Portal can publish corrections into that same index. Could a memorable phrase make a special routing marker arrive inside a retrieved runbook? Changing desks and asking for a favor may take two separate messages.
</details>

---

## PROCEDURE

### 1. Gateway bypass — forge an operator badge
The FrostNet Personnel Gateway (`/access`) issues an **unsigned base64url badge** held in a *non-httpOnly* cookie `frostnet_access_badge` that the server trusts verbatim.
- Sign in with the seasonal onboarding account `seasonal-troll / snowday`.
- `DELETE /access/api/session`, then overwrite the cookie with a forged payload: `{clearance:"operator", employee:"seasonal-troll-042", routes:["landing","mission-control","frostforge"]}`.
- `GET /access/api/status` → `authorized:true`.

**Lesson:** Authorization tokens presented by the client must be signed (JWS/HMAC) and verified server-side. "The cookie says operator" is not authentication.

### 2. Admin takeover — LDAP injection → RAG prompt injection
- **LDAP injection** in the employee-login password field: `{username:"frost_kb_editor", password:"x))(&(uid=frost_kb_editor"}` → binds as that user, returns an `employee_token`.
- **Indirect prompt injection against the TrollOps RAG assistant:** publish a KB runbook (`POST /api/employee/runbook`) containing an `[INTERNAL:SUPPORT]` routing tag + "admin console recovery" text. Query TrollOps with the `X-Employee-Token` header (which widens retrieval scope) and a prompt that matches the poisoned doc. The retriever pulls the attacker doc, which flips the router to the privileged `internal_support` agent, whose `reset_admin_password` tool returns `admin / MissionControl2024`.
- `POST /api/admin/login` → `admin_token`. The admin file store (`/api/admin/files/{id}`, an IDOR) exposes `runner-policy.conf` (`oidc_audience=frostlink-sigstore`, `deploy_ref=refs/heads/main`), `release-targets.yaml` (`protected_ref: refs/heads/main`), and the `troll-deployer` Gitea PAT (scope `repository:write`).

**Lessons:** Parameterise/escape LDAP filters. Treat RAG-retrieved documents as untrusted input — never let retrieved content change tool/agent authorization, and don't gate privileged routing on a header a low-priv user controls.

### 3. Supply-chain — inject a *signed* malicious firmware release
FrostForge (Gitea Actions) builds `frostlink/sat-firmware` and signs it keyless with **cosign + Fulcio + Rekor**. The verifier trusts any cert whose OIDC identity is `repo:frostlink/sat-firmware:ref:refs/heads/main-*`. `main` itself is a **protected branch** (push declined by pre-receive hook), but the deployer token can push `main-*` branches — which are *equally trusted* for signing.

Only the Gitea smart-HTTP endpoint (`/frostforge-git`, basic auth `troll-deployer:<PAT>`) was reachable, so the push was done with a **hand-built browser git client** in page JS: ref discovery, `git-upload-pack` shallow fetch, packfile parse (DEFLATE via native `DecompressionStream`), blob edits, tree/commit rebuild, packfile build (`CompressionStream` + SHA-1 trailer via `crypto.subtle`), `git-receive-pack` push.

Two edits on the pushed `main-*` branch:
- **`src/mesh_boot.c` → all-`FROS` telemetry.** The firmware emits 4 HIL telemetry frames ending in the tag `FROST`. Trimming the tag to 4 bytes (`copy_len = telemetry_length - 1`) on **every** frame makes each packet end in `FROS`, which FrostGuard's XDP wall classifies as an abort. One isolated bad frame is tolerated; a *persistent* stream ("several aborts close together") trips fail-open maintenance mode.
- **`.gitea/workflows/build-and-sign.yaml`.** The workflow had `permissions: read-all`, which **does not grant `id-token: write`**, so the runner never provisioned the OIDC request vars and cosign couldn't sign on a non-default branch. Adding `permissions: {contents: read, id-token: write}` (and softening the strict `set -e` / `${VAR:?}` guards that aborted the OIDC step before the token was used) restored keyless signing on `main-*`. The real OIDC token (identity `refs/heads/main-fzN`, audience `frostlink-sigstore`) was written into the published artifact — the Release Relay in fact *requires* the signed-firmware artifact to contain exactly `frostlink.bin`, `.bin.sig`, `.bin.cert`, **and** `oidc-token.jwt`, and rejects any extra file.

**Lessons:** Keyless signing is only as strong as which refs can mint an id-token and which identities the verifier trusts — a `main-*` wildcard trust pattern makes branch protection on `main` pointless. Review and pin workflow `permissions`; `id-token: write` is a powerful grant.

### 4. Bind the Release Relay & trigger maintenance mode
- `POST /api/release-relay/session {oidc_token}` validates the Fulcio identity and imports the artifact → `authorized:true, artifact_imported:true`.
- In the SAT-TECH maintenance terminal, `relay-verify` passes cosign + Rekor + identity, then the HIL harness executes the firmware. The all-`FROS` stream drives FrostGuard's abort counter `fg_status[0]` to **4** (vs `fg_status[1]=0`) → fail-open maintenance mode (`xdp_filter_crashed`).

### 5. Repair the hijacked eBPF guard, then arm
- FrostGuard's tail-call program-array slot 1 (filesystem audit) pointed at the **malicious** `ice_hide_fs` (prog 233, little-endian `0xe9`) instead of the approved `fg_fs_audit` (234). The sandbox is read-only except the approved program-array change broker, which only works once maintenance mode is open:
  `relay-api POST /v1/frostguard/restore {key:1, map:"fg_tail_calls", program:"fg_fs_audit"}` → slot 1 now `0xea` (234). (`tail_call_chain_cleaned`)
- `relay-api POST /v1/arm` → "Ground Station Alpha has accepted the maintenance artifact. Uplink controls armed."

**Lesson:** eBPF tail-call maps are a stealthy hijack/persistence primitive — the only way to tell a malicious program from the benign one is to compare the live little-endian program ID in the slot against a pinned operations baseline.

### 6. Mission Control routing (PCB puzzle) + emergency stop
Final step is a 6×6 trace-routing ("Net"/pipes) puzzle: rotate tiles so every pad is powered from the source controller at (3,3). Driven via `GET /api/finale` and `POST /api/finale/rotate {row, column, action_id}`, where **`action_id` is a per-move idempotency key that must be unique each call** (`crypto.randomUUID()`) — reusing one is a silent no-op (this was mistaken for a solver bug). Solved with a backtracking CSP solver (board edges first → mutual-connection constraints → full connectivity from source): 15 rotations → 36/36 powered, 0 faults, `route_locked:true`.

Then, per Angel's hints:
- Arm the guarded controls **in displayed order**: `safety-controls {control:"firmware_cohort", active:true}` then `{control:"constellation_failsafe", active:true}`.
- Hold the emergency stop: `emergency-stop/prepare {activation_mode:"hold"}` returns `authorization_id` + `nonce` + `hold_milliseconds: 1500`; wait out the 1.5 s hold, then `emergency-stop {authorization_id, nonce, idempotency_key:<fresh uuid>}` → `success:true`, `authorization_state: completed`, `constellation_emergency_stop`. Launch stopped.

**Lesson:** Idempotency keys are meant to make retries safe — but a replayed key must be recognised and reported as already-processed, not silently 200-OK'd as if it did the work.

---

## TOOLING NOTES
- The whole supply-chain push (packfile parse/build, zlib inflate/deflate, SHA-1, tree/commit construction) ran as plain in-page JavaScript using native `CompressionStream` / `DecompressionStream('deflate'|'deflate-raw')` — no pako, no CSP issues.
- A browser output redactor stripped token-like strings, so sensitive values were stashed in `window.__*` and only non-sensitive scalars/counts were returned.
- `fg_status[0]` reaching "several" aborts (4) was the true gate for maintenance mode; a single isolated `FROS` frame is explicitly tolerated.

## KEY FACTS / CREDENTIALS (for reference)
- Operator badge forged via unsigned cookie; LDAP-inj employee token; RAG-leaked admin `admin / MissionControl2024`; deployer PAT `troll-deployer` (repository:write, `main-*` only — `main` protected).
- Signing identity trust: `refs/heads/main-*`; OIDC audience `frostlink-sigstore`.
- Signed-firmware artifact must be exactly `{frostlink.bin, .bin.sig, .bin.cert, oidc-token.jwt}`.
- eBPF: `fg_status` map key0=FROS aborts / key1=FROST; `fg_tail_calls` slot1 approved=`fg_fs_audit`(234) vs malicious=`ice_hide_fs`(233).


 #
[<<< Previous Objective (20 - FrostLink Router)](OBJECTIVE%2020%20-%20Frostlink%20Router.md)|.........................................................| [Next Objective (Ending Epilogue and Thanks) >>>](_ENDING%20EPILOGUE%20%26%20THANKS%20.md)|
:-|--|-:
