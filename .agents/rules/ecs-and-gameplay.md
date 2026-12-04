---
trigger: glob
globs: "**/Entity.h, **/Entity.cpp, **/EntityManager.h, **/EntityManager.cpp, **/Components.h, **/Entity Components/**, **/Components/**, **/ECS/**, **/Physics/**"
description: "Architecture and performance rules for BEngine Entities, Components, Systems, fixed-dt physics, and 2D collision resolution."
---

# ECS, Gameplay & Physics Rules

1. **Zero Hot-Path String Parsing:**
   - Never parse component arguments with `std::stod`, `std::stoi`, or `std::string::substr` inside per-frame update loops.
   - In v2.0 ECS, store typed fields inside plain C++17 component structs and parse data/prefab files once at load time.
   - While maintaining legacy v1.0 components, always wrap `stoi`/`stod` in `try/catch` and validate denominators (e.g., `distance > 0` in `SnapToGrid`).

2. **No Hidden Global/Static Component State:**
   - Never use function-local `static` mutable variables inside component update functions (such as v1.0 `Draggable.cpp`); store interaction state inside the component or owning system so multiple scenes and entities work independently.

3. **Framerate-Independent Physics & Math:**
   - Scale all integration by `fixedDt`: `position += velocity * fixedDt`.
   - Use exponential damping (`velocity *= std::exp(-drag * fixedDt)`) instead of integer truncation `(int)(velocity / 2)`.
   - Compute velocity angles with `std::atan2(velocity.y, velocity.x)` rather than ad-hoc `x > y` comparisons.

4. **Collision Detection & Resolution:**
   - Never pass `std::vector<Entity*>` by value into per-entity collision routines; pass by `const&` or iterate through a spatial broadphase inside `CollisionSystem`.
   - Separate collision detection from resolution: resolve solid overlaps via Minimum Translation Vector (MTV) position separation + normal velocity projection rather than zeroing velocity after overlap.
   - Reuse the SAT/Circle/AABB routines in `Collision` for narrowphase checks rather than leaving `Collision.cpp` dead code.

5. **Scene-Scoped Entity Ownership:**
   - Entities belong to a scene-scoped `ecs::World` (or `EntityManager` owned by the `State`), referenced via generational `EntityID` handles rather than raw `Entity*` pointers to stack/member variables.
