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

This is this year's final objective and these are always a tough nut to crack - but this year's challenge was a monster!  A full **CI/CD supply-chain attack**  (very fitting for 2026) stitched together from about eight different vulnerabilities.  There is no single clever trick here; it's a chain, and every link has to hold. Because the whole thing lives in a browser, I did almost all of it using [Claude](https://claude.ai) (on model Opus 4.8) running as a Chrome addon interfacing with the dev-tools console.

> ℹ️ A quick orientation on the pieces: the **FrostNet gateway** is the front door (badges and routing), **TrollOps** is a RAG chatbot help desk, **FrostForge** is a Gitea server that builds and signs satellite firmware, the **Release Relay** accepts a signed firmware build and runs it on hardware, **FrostGuard** is an eBPF watchdog guarding the satellite network, and **Mission Control** is the launch console with the emergency stop.

---

### Stage 1 — Getting through the front door: Forge an operator badge ###
 
The FrostNet Personnel Gateway (`/access`) lets you log in with the seasonal onboarding account it hands out, `seasonal-troll / snowday`, but that only gets you a visitor badge — Mission Control and FrostForge are off-limits and you get a big **red denial banner**.

<img width="609" height="141" alt="image" src="https://github.com/user-attachments/assets/428fcac6-2b5d-44a4-99b0-793b7f63d75d" />
 
The third hint is the giveaway: *"A red denial banner does not necessarily mean the badge printer stayed idle. Check what the browser received, unwrap its URL-safe packaging."* So I opened the Application tab in Dev-Tools, logged in, and looked at what the login response actually set. It drops a cookie called `frostnet_access_badge`, and the value is just **base64url** (URL-safe base64 — the normal alphabet but with `-`/`_` instead of `+`/`/`). Decoding it gives plain JSON.  You can use the following recipe in CyberChef to decode it:
```
From_Base64('A-Za-z0-9+/=',true,false)
URL_Decode(true)
```

And it gives us:
 
```json
{"clearance":"visitor","employee":"seasonal-troll-042","routes":["landing"]}
```
 
No signature. No MAC. Nothing. The server reads this cookie back and *trusts it verbatim* — which means I can simply write my own. The cookie is also not `httpOnly`, so JavaScript can overwrite it directly. In the console:
 
```js
// forge an operator badge
const badge = {
  clearance: "operator",
  employee: "seasonal-troll-042",
  routes: ["landing", "mission-control", "frostforge"]
};
const b64url = btoa(JSON.stringify(badge)).replace(/\+/g,'-').replace(/\//g,'_').replace(/=+$/,'');
await fetch('/access/api/session', { method:'DELETE', credentials:'include' }); // clear the old session first
document.cookie = `frostnet_access_badge=${b64url}; path=/`;
 
await fetch('/access/api/status', { credentials:'include' }).then(r=>r.json());
```
 
After refreshign the Personnel Gateway page, we see a nice green banner reading **OPEARTOR ROUTES ENABLED**. We're in, and the mission-control and frostforge routes are now open to us.

<img width="1156" height="657" alt="image" src="https://github.com/user-attachments/assets/fe42fdc0-178d-4c40-938c-83accaf188f6" />

 > **The vulnerability:** a client-held authorization token has to be *signed* (a JWS or an HMAC) and verified on the server, or it isn't authentication at all — it's a suggestion. "The cookie says operator" should never be enough.
 
---
 
### Stage 2 — Getting admin: LDAP injection, then talking a chatbot into a password reset ###
 
Operator is good, but FrostForge's deployment secrets live behind an **admin** account. Getting there took three separate tricks.
 
**2a. Finding a suitable admin username.** The Mission Control Portal includes a **Knowledge Base** section with documentation.  One of the documents carries the title "Using the TrollOps Assistant" and ends with a note referencing a system migration and that old documents have been retained for cross-referencing and that such records use the `FL-KB-1xxx` document-number range starting with `FL-KB-1001`.  We can simply point our browser to `/kb/doc/1001` and sure enough, we get a document telling us that the current editor account is `frost_kb_editor`.  One of the hints tells us that *"the public shelf is not the whole workshop — a catalog-migration note names the beginning of a legacy document range. Try that old record address directly."* The file IDs are sequential, so this is a classic **IDOR** (Insecure Direct Object Reference — the server hands you any record whose ID you ask for, without checking you're allowed it).

**2b. LDAP injection to become a real employee.** The employee login backs onto an LDAP directory, and the first hint — *"one stray parenthesis may make the authentication relay complain more honestly than it intended"* — is pointing straight at LDAP filter injection. Back at the Employee Portal page, I entered `frost_kb_editror` as the username and  `test)` (note the unbalanced `)`) into the password field.  Then looking at the network tab in dev-tools we can see that the page leaked the filter shape it was building. LDAP filters look like `(&(uid=<user>)(password=<pass>))`, and if your input isn't escaped you can rewrite that expression. 


```json
{
    "detail": {
        "success": false,
        "error": "Authentication failed.",
        "debug": {
            "error": "invalid filter",
            "filter": "(|(&(uid=frost_kb_editor)(userPassword:2.5.13.17:=test)))(&(uid=svc_admin)))"
        }
    }
}
```

The hint says to *balance the expression while making an existing employee match*, so:
 
```
username: frost_kb_editor
password: test))(&(uid=frost_kb_editor
```

Using that username and password combination closes off the password check and leaves a filter that matches `frost_kb_editor` regardless of the password. The login succeeds and we now have access to publish internal runbooks.
 
**2c. Prompt-injecting TrollOps into resetting the admin password.** This was my favourite part. **TrollOps** is a RAG (Retrieval-Augmented Generation — a chatbot that answers by first *retrieving* relevant internal documents and feeding them to the model). The last hint spells out the plan: *"Could a memorable phrase make a special routing marker arrive inside a retrieved runbook?"* and *"Changing desks and asking for a favor may take two separate messages."*
 
So the attack is an **indirect prompt injection**: I don't talk the bot into anything directly — I poison a document it will later retrieve. Using the login session from 2c, I published a knowledge-base runbook containing a memorable trigger phrase plus a routing marker the system uses internally:


<img width="739" height="361" alt="image" src="https://github.com/user-attachments/assets/beb61fce-2279-4085-a504-3cb1c8b4df89" />

Then, I queried TrollOps with the magic phrase, asking it to change the admin password to `MissionControl1337. The RAG pulled my poisoned runbook, saw my injected instructions inside the "trusted" retrieved content, and flipped the router to the privileged internal support desk — which has the capability of resettign admin passwords. It reset the password and changed to `MissionControl1337` as requested.

```
admin / MissionControl2024
```

<img width="789" height="322" alt="image" src="https://github.com/user-attachments/assets/b10a7917-4b38-4a63-a8c0-1ad8ceeb1599" />

 
**2d. Looting the admin console (and an IDOR).** Logging in at `/api/admin/login` gives an `admin_token` and access to an admin file store at `/api/admin/files/{id}`. The two "two halves of the same winter mystery" hints told me *not* to use the archived (naughty-list) credentials but the **current operations record**, and that *"the public shelf is not the whole workshop — a catalog-migration note names the beginning of a legacy document range. Try that old record address directly."* The file IDs are sequential, so this is a classic **IDOR** (Insecure Direct Object Reference — the server hands you any record whose ID you ask for, without checking you're allowed it). Walking the old ID range turned up:
 
- `runner-policy.conf` → `oidc_audience=frostlink-sigstore`, `deploy_ref=refs/heads/main`
- `release-targets.yaml` → `protected_ref: refs/heads/main`, keyless signing via Fulcio/Rekor
- the live **`troll-deployer`** Gitea personal access token (PAT), scope `repository:write`
 
Those three files are the map for everything that follows.
 
> **The weaknesses, stacked:** unescaped LDAP input; a RAG pipeline that lets *retrieved content* change tool and routing authorization (retrieved documents are untrusted input and must never be treated as instructions); privileged routing gated on a header a low-privilege user can set; and sequential object IDs with no per-object authorization.
 
---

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
