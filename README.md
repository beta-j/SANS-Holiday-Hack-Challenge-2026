# 🎄 SANS Holiday Hack Challenge 2026 — Write-Up

![Challenge](https://img.shields.io/badge/SANS-Holiday_Hack_2026-c8102e)
![Objectives](https://img.shields.io/badge/Objectives-21%2F21-2ea44f)
![Bonus](https://img.shields.io/badge/Bonus%20Objectives-3-lightgrey)
![Made with](https://img.shields.io/badge/Human%20%2B%20AI-orchestrated-5b2d8e)

My write-ups for the [SANS Holiday Hack Challenge 2026](https://2026.holidayhackchallenge.com/).
Submitted on the **31st December 2026**.

This is my **9th Holiday Hack Challenge** and the **6th** time I've completed every objective.
Each page is a first-person walkthrough; the solutions are also restated as a professional
security assessment in the report linked below.

> [!IMPORTANT]
> 📄 **[Customer-style Penetration Test Report](PENTEST-REPORT.md)** — all findings with
> CVSS, CWE and MITRE ATT&CK mappings.
> 🤖 **[AI Orchestration write-up](AI-ORCHESTRATION.md)** — the human–AI methodology,
> tooling, validation and failure handling behind these solves.

---

## 📋 Objectives

| # | Objective | Difficulty | Category | Status |
|---|-----------|------------|----------|:------:|
| 1 | [Holiday Hack Orientation](OBJECTIVE%2001%20-%20Holiday%20Hack%20orientation.md) | ❄️ | Onboarding | ✅ |
| 2 | [SQL Injection](OBJECTIVE%2002%20-%20SQL%20Injection.md) | ❄️ | Web — SQLi | ✅ |
| 3 | [The Shared Responsibility Sorting Game](OBJECTIVE%2003%20-%20The%20Shared%20Responsibility%20Sorting%20Game.md) | ❄️ | Cloud | ✅ |
| 4 | [CLI Whetstone](OBJECTIVE%2004-%20CLI%20Whetstone.md) | ❄️ | Linux CLI | ✅ |
| 5 | [DTMF](OBJECTIVE%2005%20-%20DTMF.md) | ❄️ | Forensics — audio | ✅ |
| 6 | [SARIF](OBJECTIVE%2006%20-%20SARIF.md) | ❄️ | Secure code review | ✅ |
| 7 | [Holiday Hack Hero](OBJECTIVE%2007%20-%20Holiday%20Hack%20Hero.md) | ❄️❄️ | Web — game logic | ✅ |
| 8 | [Reversing Introduction](OBJECTIVE%2008%20-%20%20Reversing%20Introduction.md) | ❄️❄️ | Reverse engineering | ✅ |
| 9 | [Buffer Overflow](OBJECTIVE%2009%20-%20Buffer%20Overflow.md) | ❄️❄️❄️ | Binary exploitation | ✅ |
| 10 | [3D Jigsaw Pyramid](OBJECTIVE%2010%20-%203D%20Jigsaw%20Pyramid.md) | ❄️❄️ | Web — game logic | ✅ |
| 11 | [5n4ck3y](OBJECTIVE%2011%20-%205n4ck3y.md) | ❄️❄️ | Web — prototype pollution | ✅ |
| 12 | [Race Condition](OBJECTIVE%2012%20-%20Race%20Condition.md) | ❄️❄️ | Linux — TOCTOU | ✅ |
| 13 | [Cold Trail](OBJECTIVE%2013%20-%20Cold%20Trail.md) | ❄️❄️ | Blue team — DFIR | ✅ |
| 14 | [Santa's Game of Ice](OBJECTIVE%2014%20-%20Santas%20Game%20of%20Ice.md) | ❄️❄️❄️ | Web — authorisation (BOLA) | ✅ |
| 15 | [Holiday Hack Z: Freezer Dream Tournament](OBJECTIVE%2015%20-%20Holiday%20Hack%20Z%20-%20Freezer%20Dream%20Tournament.md) | ❄️❄️❄️ | Game hacking — RE | ✅ |
| 16 | [Holiday Portal](OBJECTIVE%2016%20-%20Holiday%20Portal.md) | ❄️❄️❄️❄️ | Game hacking — memory | ✅ |
| 17 | [3D Printer](OBJECTIVE%2017%20-%203D%20Printer.md) | ❄️❄️❄️❄️ | IoT — multi-stage | ✅ |
| 18 | [Kubernetes Introduction](OBJECTIVE%2018%20-%20Kubernetes%20Introduction.md) | ❄️❄️❄️ | Cloud — container | ✅ |
| 19 | [Prishing](OBJECTIVE%2019%20-%20Prishing.md) | ❄️❄️❄️ | Red team — phishing | ✅ |
| 20 | [FrostLink Router](OBJECTIVE%2020%20-%20Frostlink%20Router.md) | ❄️❄️❄️❄️ | Hardware — firmware RE | ✅ |
| 21 | [FrostLink Sabotage](OBJECTIVE%2021%20-%20Frostlink%20Sabotage.md) | ❄️❄️❄️❄️❄️ | Supply chain — finale | ✅ |
| ★ | [Bonus — NemetwIISt](_BONUS%20OBJECTIVE%20-%20NemetwIISt.md) | — | Web - RCE | ✅ |
| ★ | [Bonus — NemetwIISt: Security Desk](_BONUS%20OBJECTIVE%20-%20NemetwIISt%20-%20Security%20Desk.md) | — | Web - SecOps | ✅ |
| ★ | [Bonus — Obtaining Custom Pyramid Hats](_BONUS_OBJECTIVE%20-%20Obtaining%20Custom%20Pyramid%20Hats.md) | — | Web — hidden functionality | ✅ |

📖 [Narrative](_Narrative.md) · 🏁 [Ending Epilogue & Thanks](_ENDING%20EPILOGUE%20%26%20THANKS%20.md)


---

## 🗂️ Reports & method

- **[PENTEST-REPORT.md](PENTEST-REPORT.md)** — executive summary, 14 findings (CVSS / CWE / ATT&CK)
- **[AI-ORCHESTRATION.md](AI-ORCHESTRATION.md)** — how AI was used and, how its output was validated.

## ⚙️ Tools used across the challenge

Browser dev-tools · curl · nmap · Audacity · CyberChef · Ghidra · pwntools · Wireshark · `gdsdecomp` · ReClass.NET · `squashfs-tools` · openssl · qrencode · `iisniper`

---

*Thanks as ever to [CounterHack](https://www.counterhack.com/) and [SANS](https://www.sans.org/), and to the Discord community.*
