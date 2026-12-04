---
name: gui-and-state-builder
description: >-
  Use this skill when creating a new game State (Init, OnEvent, FixedUpdate, Update, Draw, Pause, Resume)
  or implementing/refactoring BEngine UI widgets (UIWidget, UIScene, UIAssembler, Button, Label,
  ProgressBar, Hotbar) with RAII ownership and responsive GUIview scaling.
---

# BEngine State & Retained GUI Builder

Consult [state-and-widget-templates.md](./references/state-and-widget-templates.md) for C++17 reference implementations.

## Part 1 — Creating a Safe Game `State`
1. Create `include/BEngine/States/<Name>State.h` (or `include/States/` in v1.0) and its `.cpp` counterpart.
2. Inherit from `State` with `override` on `Init`, `OnEvent` / `HandleInput`, `FixedUpdate`, `Update`, `Draw`, `Pause`, and `Resume`.
3. **Scene-Scoped Ownership:** Own entities (`ecs::World`) and interface widgets (`ui::UIScene`) as members of the `State`. **Never** pass `&memberEntity` into a global `EntityManager` that outlives the state.
4. Register state transitions exclusively via `StateMachine::AddState(std::make_unique<NextState>(ctx), isReplacing)` or `StateMachine::RemoveState()`.
5. Verify that popping the state triggers `Resume()` on the underlying state safely (and does nothing if the stack becomes empty).

## Part 2 — Creating or Refactoring a `UIWidget`
1. Inherit from `UIWidget` (or `UI::BaseEntity` during M0) and implement every pure virtual method with `override`.
2. Initialize all state fields (`m_visible = true`, `m_enabled = true`, `m_hovered = false`, `m_pressed = false`) in member initializers.
3. **Visibility:** Check `if (!m_visible) return;` in `OnEvent`, `Update`, and `Draw`. Never move hidden widgets to `(-1000, -1000)`.
4. **Safe Data Binding:** Use explicit setters (`SetValue(float)`, `SetText(std::string)`) or `std::function` callbacks (`onClick`, `valueProvider`) — never raw `int*` / `float*` external pointers.
5. **Responsive Anchors:** Implement `OnViewportResized(const sf::Vector2f& viewportSize)` so widgets reposition cleanly when `sf::Event::Resized` updates `uiView`.
6. Register the widget inside `UIScene` / `GUIManager` via `std::make_unique<Widget>(...)` and update `CMakeLists.txt` / `BEngine.cbp`.

## Validation Checklist
- Switching states twice (`Push` -> `Pop` -> `Push`) causes zero leaks and zero dangling pointers.
- Resizing the window keeps button hitboxes aligned with rendered sprites under `uiView`.
- Calling `Set()` or `Remove()` with a nonexistent widget name fails gracefully without inserting `nullptr`.
