---
name: v2-migration-playbook
description: >-
  Use this skill when planning or executing any milestone (M0 through M5) of the BEngine v1.0-to-v2.0
  evolution, coordinating specialized subagents, preserving buildability via Strangler Fig migration,
  and enforcing milestone exit gates.
---

# BEngine v1.0 → v2.0 Migration Playbook

Always consult `@docs/ARCHITECTURE_V2.md` and `@docs/IMPROVEMENT_PLAN_V2.md` before starting a milestone.

## Strangler-Fig Migration Principle
Never perform a "big-bang" rewrite that leaves the repository unbuildable across commits. Every milestone (`M0`–`M5`) must end with a compiling engine, passing automated tests (from M1 onward), and a `PASS` verdict from `bengine-auditor`.

## Standard Milestone Execution Sequence
For each milestone (`M0`–`M5`):
1. **Architectural Scope (`bengine-architect`):** Confirm target interfaces, file boundaries, and exact tasks for the milestone.
2. **Parallel Implementation:**
   - Delegate build/tooling/tests to `build-and-qa-engineer`.
   - Delegate ECS/physics/collision/prefabs to `ecs-physics-specialist`.
   - Delegate rendering/camera/assets/audio/states/GUI to `rendering-ui-specialist`.
3. **Build & Test Verification (`build-and-qa-engineer`):** Run `verify_repo_health.ps1` (with `-Strict` after M0), compile cleanly with warnings enabled, and run `ctest --output-on-failure`.
4. **Adversarial Audit (`bengine-auditor`):** Run the 8-point audit over all changed files and verify remediated defects.
5. **Post-Cycle Documentation & Blueprint Drift Check:** Before closing the cycle, inspect `docs/IMPROVEMENT_PLAN_V2.md`, `docs/ARCHITECTURE_V2.md`, `.agents/AGENTS.md`, `.agents/README.md`, `.agents/skills/bug-and-memory-audit/references/v1-known-bugs-checklist.md`, `readme.md`, and any active conversation blueprint/plan artifact to determine whether paths, defect statuses, ADRs, or milestone progress changed; update every affected document.
6. **Atomic Commits & Exit Gate (`commitador`):** Follow `.agents/skills/commitador/SKILL.md` to record each verified logical unit (including the post-cycle doc sync) as an atomic English Conventional Commit (never blind `git add .`, keeping build files synchronized). Proceed to the next milestone only when build, tests, doc sync, and audit verdict are all `PASS`, and request explicit user confirmation before any `git push`.

## Milestone Quick Reference
| Milestone | Focus | Key Exit Gate |
| :--- | :--- | :--- |
| **M0 (v1.1)** *(Done)* | Critical bugfixes, orphan cleanup, header hygiene | `verify_repo_health.ps1 -Strict` passes; all M0 bugs fixed |
| **M1 (v1.2)** | `CMakeLists.txt`, `Engine::Init`/`Run`, `Logger`, `EngineConfig` | `bengine_core`, `bengine_sandbox`, `bengine_tests` build & pass `ctest` |
| **M2 (v1.5)** | `EventBus`, Action-Mapped `InputManager`, `Camera2D`, `AudioManager`, `SpriteSheet` | Resize keeps world+UI aligned; polyphonic SFX + streaming music verified |
| **M3 (v1.8)** | Typed Sparse-Set `ecs::World` per `State`, fixed-`dt` physics, SAT/AABB MTV collision | Zero hot-path string parsing; deterministic physics & MTV tests pass |
| **M4 (v1.9)** | Retained `UIScene`, `UIWidget`, `UIStyleSheet`, `UIAssembler`, complete widgets | Zero GUI leaks; `Button`, `Label`, `ProgressBar`, `Hotbar` functional |
| **M5 (v2.0)** | JSON `PrefabLoader`, F3 `DebugOverlay`, full sandbox demo, CI | Windows + Linux CI green; `readme.md` updated; tag `v2.0.0` |
