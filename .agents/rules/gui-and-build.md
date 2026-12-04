---
trigger: glob
globs: "**/GUI/**, **/UI/**, **/CMakeLists.txt, *.cmake, *.cbp"
description: "GUI widget lifecycle, safe data binding, UI coordinate space, and CMake/Code::Blocks build synchronization rules."
---

# GUI & Build System Rules

1. **Widget Ownership & Polymorphic Safety:**
   - Store widgets in `GUIManager` / `UIScene` using `std::unique_ptr<UI::BaseEntity>` (or `std::unique_ptr<bengine::ui::UIWidget>`).
   - Never call `elements.erase(name)` or `elements.clear()` on raw owning pointers.
   - Always look up named widgets with `auto it = elements.find(name); if (it != elements.end())` — never `elements[name]->...`, which default-inserts `nullptr` and crashes.

2. **Non-Destructive Visibility & Safe Data Binding:**
   - Toggle visibility purely via a `bool visible = true` flag checked in `Update` and `Draw`. Never move hidden widgets off-screen to `(-1000, -1000)`.
   - Do not bind widgets like `Bar` / `UIProgressBar` to raw external `float*` or `int*` pointers. Use explicit setter methods (`SetValue(float)`) or `std::function<float()>` callbacks.
   - Respect the `font` parameter when creating text widgets instead of hardcoding `BUTTON_FONT`.
   - Ensure every concrete widget implements all pure virtual methods of its base class with `override`.

3. **UI Coordinate Space & Responsiveness:**
   - Convert mouse coordinates using `window.mapPixelToCoords(mousePixelPos, uiView)` consistently for hit-testing.
   - Support anchor-based positioning (`OnViewportResized`) so widgets stay aligned when the window resizes.

4. **Build Configuration Synchronization:**
   - Whenever adding, removing, or renaming `.cpp` or `.h` files, update `CMakeLists.txt` (and `BEngine.cbp` while legacy Code::Blocks support is retained).
   - Never commit build artifacts (`bin/`, `obj/`, `build/`, `*.res`, `log.txt`) or new spaces in source paths.
