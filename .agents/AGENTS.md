# BEngine — Workspace Agent Guide

## 1. Project Identity & Current Baseline
- **Project:** **BEngine**, a lightweight, didactic 2D C++ game engine built on **SFML 2.x** (targeting C++17 and SFML 2.6 / SFML 3-ready interfaces).
- **Versioning Baseline:** The current repository state is treated as **BEngine v1.0** (even though `readme.md` mentions `v0.4` and `Engine.h` defines `title = "BEngine 3.0"`). All ongoing architectural work targets **BEngine v2.0**.
- **Canonical Blueprints:**
  - Target Architecture (v2.0): @docs/ARCHITECTURE_V2.md
  - v1.0 Technical Diagnosis & Roadmap (M0–M5): @docs/IMPROVEMENT_PLAN_V2.md

## 2. Repository Map & Known v1.0 Hazards
- `include/` & `src/`: Core v1.0 engine (`Engine`, `StateMachine`, `State`, `AssetManager`, `InputManager`, `Entity`, `EntityManager`, `Collision`, `Log`, `DEFINITIONS`).
- `src/Entity Components/`: v1.0 string-dispatched components (`Bullet`, `Debug`, `Draggable`, `Gravity`, `Movement`, `Rotate`, `SnapToGrid`, `Solid`, `Wrap`). **Note the space in the directory name** — planned for rename to `src/Components/` in Milestone M0.
- `include/GUI/` & `src/GUI/`: `UI::BaseEntity`, `GUIManager`, `Button`, `Text`, incomplete `Bar` & `Hotbar`, and empty stub `UI_Assembler`.
- `include/States/` & `src/States/`: Currently only `SplashState`.
- `resources/`: Runtime assets including required fallbacks (`textures/missing.png`, `textures/icon.png`, `fonts/arial.ttf`, `audios/missing.wav`).
- `BEngine.cbp`: Legacy Code::Blocks Release-only project file (to be superseded by `CMakeLists.txt` in Milestone M1).
- **Orphan / Non-Compiling Legacy Files (DO NOT include or extend):**
  - `include/Database.h`, `src/Database.cpp` (unrelated football manager code referencing missing `player.h`, `team.h`, `league.h`).
  - `include/Game.h`, `src/Game.cpp` (pre-`Engine` wrapper redefining `struct GameData` — ODR violation if included with `Engine.h`).

## 3. Non-Negotiable Engineering Invariants
1. **No Namespace Pollution in Headers:** Never write `using namespace std;` in any `.h` / `.hpp` file.
2. **Exact Include Casing:** Always match exact disk casing (e.g., `#include "Log.h"`, never `#include "log.h"`).
3. **Platform Isolation:** Wrap Windows-only headers and calls (`<windows.h>`, `ShowWindow`, `GetConsoleWindow`) in `#ifdef _WIN32`.
4. **Strict RAII & Ownership:** Never introduce owning raw pointers (`new`/`delete`). Use `std::unique_ptr`, value types, or generational handles (`EntityID`). Every polymorphic base class (`State`, `UI::BaseEntity`, `UIWidget`, `ISystem`) MUST declare `virtual ~ClassName() = default;`.
5. **Fixed-Timestep Simulation vs. Pure Rendering:** Physics, movement, and collision resolution MUST execute inside fixed-timestep `dt` updates (`FixedUpdate(fixedDt)`). `Draw` / `Render` MUST NOT mutate simulation state.
6. **SFML Resource Stability:** `sf::Sprite` and `sf::Text` store raw pointers to `sf::Texture` and `sf::Font`. Never store textures/fonts in containers that invalidate element addresses on insert (such as `std::vector`), and keep fallback keys strictly lowercase (`"missing"`, `"arial"`).
7. **Zero Hot-Path String Parsing:** Do not add per-frame `std::stod`, `std::stoi`, or `std::string::substr` parsing inside update loops; parse configs/prefabs once at load time.

## 4. Language & Communication Convention
- **Codebase:** Write C++ identifiers, header/source comments, log messages, and Git commit messages in **English** (matching the existing C++ source style).
- **Documentation & User Communication:** Write architectural plans, reports, and user replies in **Portuguese (pt-BR)** (or match the user's prompt language).

## 5. Custom Subagent Delegation Matrix
Delegate specialized tasks via `invoke_subagent` to the workspace subagents in `.agents/agents/`:

| Subagent | Scope & When to Invoke | Access |
| :--- | :--- | :--- |
| `bengine-architect` | Design v2.0 module APIs, plan refactors, review boundaries against `docs/ARCHITECTURE_V2.md` | Read-only |
| `ecs-physics-specialist` | Implement/migrate Entities, Typed ECS, Systems, fixed-`dt` physics, SAT/AABB/MTV collision, JSON prefabs | Read/Write |
| `rendering-ui-specialist` | Implement/fix SFML Views/`Camera2D`, `AssetManager`, polyphonic `AudioManager`, `StateMachine`, `States`, and `GUI`/`UI` | Read/Write |
| `build-and-qa-engineer` | Set up/maintain `CMakeLists.txt`, `BEngine.cbp`, MinGW/MSVC builds, DLL staging, Catch2/CTest, CI | Read/Write |
| `bengine-auditor` | Adversarial C++/SFML review for UB, leaks, dangling pointers, 60 FPS hot-path regressions, milestone exit gates | Read-only |

## 6. Workspace Skills Index
Activate skills from `.agents/skills/` on demand for structured procedures:

| Skill | Use When |
| :--- | :--- |
| `cmake-build-and-test` | Configuring CMake, linking SFML, staging Windows DLLs, running `verify_repo_health.ps1` or `ctest` |
| `ecs-component-workflow` | Adding or migrating v1.0 components / v2.0 typed ECS components, systems, and prefabs |
| `gui-and-state-builder` | Creating new `State` scenes or fixing/building `UIWidget` / `UIAssembler` interfaces |
| `asset-audio-pipeline` | Managing textures, sprite-sheet animations, fonts, `sf::Sound` pools, `sf::Music`, and fallback assets |
| `bug-and-memory-audit` | Running the 7-point C++/SFML static audit or tracking v1.0 defect remediation |
| `v2-migration-playbook` | Executing Milestones M0–M5 from v1.0 to v2.0 with Strangler Fig safety gates |
| `commitador` | Creating atomic English Conventional Commits, validating staged C++/SFML files, and coordinating explicit user-confirmed `git push` |
