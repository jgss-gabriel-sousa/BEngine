# BEngine v1.0 Known Bugs & Technical Debt Checklist

Track remediation across Milestones M0–M4 (`[ ]` open, `[x]` fixed and verified):

## Critical (Crash / UB / Memory Corruption)
- [x] **M0** `src/StateMachine.cpp:17-19` — Inverted `if (states.empty()) states.top()->Resume();` fixed (`!states.empty()` + re-entrant flag clearing + `StateMachine::Clear()`).
- [x] **M0** `include/StateMachine.h:26-28` — Uninitialized booleans `isRemoving`, `isAdding`, `isReplacing` initialized to `false`.
- [x] **M0** `src/Engine.cpp:118-126` — `frameTime` initialized and computed before `UpdateEngineInfo(frameTime)`; `title` passed to `window.create()`.
- [x] **M0** `src/AssetManager.cpp:84` — `GetAnimation` fixed to `_textures.at("missing")` (lowercase) and `LoadTexture` guarded against missing fallback.
- [x] **M0** `src/AssetManager.cpp:179-188` — `CheckContent` covers `"texture"`, `"animation"`, `"font"`, `"audio"` with fallback `return false;`.
- [x] **M0/M3** `include/States/SplashState.h` & `src/States/SplashState.cpp` — M0 UAF fixed via `EntityManager::CreateEntity` (`std::unique_ptr`), `~SplashState()` cleanup, `GameData` destruction ordering, and `StateMachine::Clear()`; full per-`State` `ecs::World` scheduled for M3.
- [x] **M0/M4** `include/GUI/UI.h` — Added `virtual ~BaseEntity() = default;` (retained `UIWidget` redesign scheduled for M4).
- [x] **M0/M4** `src/GUI/GUIManager.cpp` — Migrated to `std::unique_ptr<UI::BaseEntity>`, safe `elements.find(name)` lookups in `Set`/`getReturn`, and `AddText` font fix (retained `UIScene` scheduled for M4).
- [x] **M0/M4** `include/GUI/Button.h` & `src/GUI/Button.cpp` — Initialized `visible = true`, `clicked = false`, `framesBetweenClick = -1`; removed destructive `(-1000, -1000)` teleport (full `UIButton` scheduled for M4).
- [x] **M0/M3** `src/Components/SnapToGrid.cpp` & `Bullet.cpp` — Guarded `std::stoi`/`std::stod` in `try/catch` and checked `distance <= 0` (typed ECS components scheduled for M3).

## High (Architecture / Performance / Resource Bottlenecks)
- [ ] **M1** `src/main.cpp:13` & `src/Engine.cpp:18` — `Engine()` executes `this->Run()` inside its constructor.
- [ ] **M1** `src/Log.cpp` — Logs buffered in memory until exit (`LogWrite()`); all logs lost on crash.
- [ ] **M2** `src/Engine.cpp:86-105` — `GlobalWindowEvents()` swallows all `pollEvent` events, resets `GUIview = getDefaultView()` every frame (breaking resize), and leaves `CorrectUIScale` unimplemented.
- [ ] **M2** `include/AssetManager.h:43` & `src/AssetManager.cpp:53-75` — Monophonic single `sf::Sound sound;` (no polyphony, no `sf::Music`), and `LoadAnimation` allocates 1 `sf::Texture` per frame instead of `sf::IntRect` sprite sheets.
- [ ] **M3** `src/Engine.cpp:140-154` & `src/EntityManager.cpp` — `EntityManager::Update` runs outside the `fixedDt` loop, mixes update + `window.draw`, truncates velocity with `(int)(v/2)`, and re-parses component strings every frame.
- [ ] **M3** `src/Components/Solid.cpp` & `include/Collision.h` — `Solid` now receives `const std::vector<Entity*>&` (M0), but $O(N^2)$ overlap zeroing velocity and unused `Collision.cpp` SAT/Circle integration remain scheduled for M3.

## Medium / Low (Incomplete Modules & Portability Hygiene)
- [x] **M0** Orphan non-compiling files `include/Database.h`, `src/Database.cpp`, `include/Game.h`, `src/Game.cpp` removed.
- [x] **M0** `using namespace std;` removed from all 5 headers (`AssetManager.h`, `Entity.h`, `Components.h`, `GUIManager.h`, `Button.h`) and all `std::` symbols qualified.
- [x] **M0** Lowercase `#include "log.h"` fixed to `"Log.h"`; `<windows.h>` guarded with `#ifdef _WIN32` in `src/main.cpp`; `src/Entity Components/` renamed to `src/Components/` and synced in `BEngine.cbp` with `-std=c++17`.
- [ ] **M3** `src/Components/Rotate.cpp`, `Draggable.cpp` — `Rotate` `"gradually"` is still an empty stub and `Draggable` still uses function-local `static` state (note: `Entity::GetVelocityAngle` `atan2`, `RemoveComponent` erase fix, and `Movement` `"wasd"` support were fixed early in M0).
- [ ] **M4** `include/GUI/Bar.h`, `Hotbar.h`, `UI_Assembler.h` — `Bar`/`Hotbar` full `UIWidget` redesign and `UIAssembler` implementation remain scheduled for M4 (note: `Bar::Return` UB, `Hotbar::actualSelected`, and `Text::Set`/`Draw` visibility were stabilized in M0).
