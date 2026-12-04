---
trigger: glob
globs: "**/Engine.h, **/Engine.cpp, **/AssetManager.h, **/AssetManager.cpp, **/InputManager.h, **/InputManager.cpp, **/Collision.h, **/Collision.cpp, **/State.h, **/StateMachine.h, **/StateMachine.cpp, **/States/**, **/Graphics/**, **/Audio/**"
description: "SFML 2.x/3.x game loop, fixed-timestep simulation, sf::View resize handling, event polling, and GPU/audio resource lifetime invariants."
---

# SFML Loop, Rendering, States & Resource Rules

1. **Engine Lifecycle & Single Event Loop:**
   - Never invoke `Run()` inside `Engine`'s constructor; separate `Init()`, state registration, `Run()`, and shutdown.
   - Poll `window.pollEvent(event)` in a single central loop per frame and dispatch events to `InputManager`, `Camera2D`/`UI` resize handlers, `EventBus`, and the active `State` (`OnEvent`). Never discard non-window events.
   - Always initialize `frameTime`, `accumulator`, and `interpolation` before reading them, and clamp `frameTime` (e.g., `<= 0.25f`) to avoid spiral-of-death.

2. **Fixed Timestep vs. Pure Rendering:**
   - Run gameplay, physics, and collision updates strictly inside `while (accumulator >= fixedDt)`.
   - Keep `Draw` / `Render` read-only with respect to simulation state; use `alpha = accumulator / fixedDt` only for visual interpolation.

3. **Camera & `sf::View` Resize Safety:**
   - Initialize `worldView` from the actual window resolution (do not leave SFML's default `1000x1000` view uninitialized).
   - On `sf::Event::Resized`, update both size and center (e.g., `uiView.reset(sf::FloatRect(0.f, 0.f, w, h))`). Never overwrite `GUIview` with `window.getDefaultView()` on every frame.

4. **StateMachine Stack Invariants:**
   - Initialize `isRemoving = false`, `isAdding = false`, and `isReplacing = false`.
   - After `states.pop()`, check `if (!states.empty())` before calling `states.top()->Resume()`.
   - Never register addresses of `State` member variables (`&entity`) into a global manager that outlives the `State`.

5. **Asset & Audio Lifetime Invariants:**
   - Keep `sf::Texture`, `sf::Font`, and `sf::SoundBuffer` in address-stable associative containers (`std::map` / `std::unordered_map`) so bound `sf::Sprite`, `sf::Text`, and `sf::Sound` pointers never dangle.
   - Use strictly lowercase fallback tags (`"missing"`, `"arial"`). Never call `.at("Missing")` with mismatched case.
   - Prefer `sf::IntRect` sprite-sheet frames over allocating one `sf::Texture` per animation frame.
   - Use a pool of `sf::Sound` voices for concurrent SFX and `sf::Music` for streaming background tracks; never share a single `sf::Sound` instance for the whole engine.
