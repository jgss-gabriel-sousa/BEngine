# BEngine v1.0 Known Bugs & Technical Debt Checklist

Track remediation across Milestones M0–M4 (`[ ]` open, `[x]` fixed and verified):

## Critical (Crash / UB / Memory Corruption)
- [ ] **M0** `src/StateMachine.cpp:17-19` — Inverted `if (states.empty()) states.top()->Resume();` (SEGFAULT on popping last state; must be `!states.empty()`).
- [ ] **M0** `include/StateMachine.h:26-28` — Uninitialized booleans `isRemoving`, `isAdding`, `isReplacing` (must default to `false`).
- [ ] **M0** `src/Engine.cpp:118-126` — Uninitialized `frameTime` passed to `UpdateEngineInfo(frameTime)` on frame 1 before computation on line 131.
- [ ] **M0** `src/AssetManager.cpp:84` — `GetAnimation` calls `_textures.at("Missing")` (capital `M`) instead of `"missing"` (`std::out_of_range` crash).
- [ ] **M0** `src/AssetManager.cpp:179-188` — `CheckContent` missing `return false;` when `type != "texture"` (UB).
- [ ] **M0/M3** `include/States/SplashState.h:20-21` & `src/States/SplashState.cpp:23-24` — Stack/member `entity` and `entity2` raw pointers pushed into global `data->entities` (Use-After-Free on state pop/replace).
- [ ] **M0/M4** `include/GUI/UI.h:7-13` — `UI::BaseEntity` lacks `virtual ~BaseEntity() = default;`.
- [ ] **M0/M4** `src/GUI/GUIManager.cpp:25-49` — `Remove()`/`Reset()` leak `new`-allocated raw pointers; `Set()` uses `elements[name]->Set(...)` (inserts `nullptr` on missing key); `getReturn()` has no fallback return (UB).
- [ ] **M0/M4** `include/GUI/Button.h:27-28` & `src/GUI/Button.cpp:3-24` — `visible` and `clicked` uninitialized; `!visible` permanently moves button to `(-1000, -1000)`.
- [ ] **M0/M3** `src/Entity Components/SnapToGrid.cpp:4` — Unguarded `stoi(argument)` and unchecked division by `distance == 0`.

## High (Architecture / Performance / Resource Bottlenecks)
- [ ] **M1** `src/main.cpp:13` & `src/Engine.cpp:18` — `Engine()` executes `this->Run()` inside its constructor; window title `title` unused (`""`).
- [ ] **M1** `src/Log.cpp` — Logs buffered in memory until exit (`LogWrite()`); all logs lost on crash.
- [ ] **M2** `src/Engine.cpp:86-105` — `GlobalWindowEvents()` swallows all `pollEvent` events, resets `GUIview = getDefaultView()` every frame (breaking resize), leaves `worldView` at SFML's `1000x1000` default, and leaves `CorrectUIScale` unimplemented.
- [ ] **M2** `include/AssetManager.h:43` & `src/AssetManager.cpp:53-75` — Monophonic single `sf::Sound sound;` (no polyphony, no `sf::Music`), and `LoadAnimation` allocates 1 `sf::Texture` per frame instead of `sf::IntRect` sprite sheets.
- [ ] **M3** `src/Engine.cpp:140-154` & `src/EntityManager.cpp:11-59` — `EntityManager::Update` runs outside the `fixedDt` loop, mixes update + `window.draw`, truncates velocity with `(int)(v/2)`, and re-parses component strings every frame.
- [ ] **M3** `src/Entity Components/Solid.cpp:3-20` & `include/Collision.h` — Passes `vector<Entity*>` by value every frame, performs $O(N^2)$ overlap checks that zero velocity after collision (sticking objects), while `Collision.cpp` SAT/Circle routines sit unused.

## Medium / Low (Incomplete Modules & Portability Hygiene)
- [ ] **M0** Orphan non-compiling files `include/Database.h`, `src/Database.cpp`, `include/Game.h`, `src/Game.cpp`.
- [ ] **M0** `using namespace std;` in 5 headers (`AssetManager.h`, `Entity.h`, `Components.h`, `GUIManager.h`, `Button.h`).
- [ ] **M0** Lowercase `#include "log.h"` mismatch vs `include/Log.h`; unguarded `#include <windows.h>` in `src/main.cpp`; space in `src/Entity Components/`.
- [ ] **M3** `src/Entity.cpp:28-73` — `GetVelocityAngle` does not use `atan2` and `velocityAngle` is uninitialized; `RemoveComponent` skips adjacent matches during forward-index erase.
- [ ] **M3** `src/Entity Components/Movement.cpp`, `Rotate.cpp`, `Draggable.cpp` — `Movement` defaults non-`"arrows"` keys all to `A`; `Rotate` `"gradually"` is empty stub; `Draggable` uses function-local `static` state.
- [ ] **M4** `include/GUI/Bar.h`, `Hotbar.h`, `Text.cpp`, `UI_Assembler.h` — `Bar`/`Hotbar` do not match `UI::BaseEntity` virtual signatures (commented out in `GUIManager`); `Text::Set` empty, `Text::Draw` ignores `visible`, `AddText` ignores `font`; `UI_Assembler` empty.
