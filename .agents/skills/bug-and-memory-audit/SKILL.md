---
name: bug-and-memory-audit
description: >-
  Use this skill when auditing BEngine C++/SFML code for memory leaks, undefined behavior, dangling pointers,
  hot-path 60 FPS performance issues, or cross-platform portability defects, or when tracking remediation of
  known v1.0 bugs before signing off a milestone.
---

# BEngine 7-Point Static & Memory Audit

Review [v1-known-bugs-checklist.md](./references/v1-known-bugs-checklist.md) for the complete baseline catalog of v1.0 defects.

## Step 1 — Run Automated Repo Health Check
```powershell
powershell -ExecutionPolicy Bypass -File .agents/skills/cmake-build-and-test/scripts/verify_repo_health.ps1
```

## Step 2 — Inspect All 7 Audit Dimensions
1. **RAII & Polymorphic Ownership:** Search for `new `, `delete `, raw owning pointers in containers (`std::vector<Entity*>`, `std::map<..., BaseEntity*>`), and polymorphic base classes lacking `virtual ~Class() = default;`.
2. **State & Scene Lifetime Safety:** Verify `StateMachine::ProcessStateChanges()` checks `!states.empty()` before `states.top()->Resume()`, and confirm no `State` registers `&member` into a global manager.
3. **Uninitialized Fields & Missing Returns:** Audit constructors and locals (`isRemoving`, `frameTime`, `visible`, `clicked`, `velocityAngle`) and confirm every non-`void` function returns on all branches.
4. **SFML Resource & View Invariants:** Check fallback tags (`"missing"`, `"arial"`), container address stability for `sf::Texture`/`sf::Font`, and `sf::Event::Resized` view updates (`worldView` + `uiView`).
5. **Fixed-Timestep Determinism:** Confirm physics/movement/collision execute inside `while (accumulator >= fixedDt)`, scale by `dt`, and never truncate velocity via `(int)(v / 2)`.
6. **60 FPS Hot-Path Efficiency:** Flag any `stod`/`stoi`/`substr` calls inside per-frame loops, by-value `std::vector` parameters in collision checks, or function-local `static` mutable state in components.
7. **Portability & Hygiene:** Confirm zero `using namespace std;` in headers, exact case-matching `#include`s, `#ifdef _WIN32` around `<windows.h>`, and no orphan non-compiling files.

## Step 3 — Emit Structured Verdict
Group findings under `CRITICAL`, `HIGH`, `MEDIUM`, and `LOW` with exact `file:line` references and concrete fixes. Return **PASS** only when zero `CRITICAL` and zero `HIGH` findings remain in the audited scope.
