---
name: ecs-component-workflow
description: >-
  Use this skill when adding, refactoring, or migrating BEngine entities, components, physics behaviors,
  collision solvers, or data-driven prefabs — covering both legacy v1.0 component maintenance and the
  v2.0 typed Sparse-Set ECS architecture.
---

# BEngine ECS & Component Workflow

Choose the mode matching the current repository milestone:

## Mode A — Maintaining v1.0 Components (Before Milestone M3)
1. Declare the component function in `include/Components.h` without adding `using namespace std;`.
2. Implement it in `src/Components/<Name>.cpp` (or `src/Entity Components/` prior to M0 rename):
   - Wrap any `std::stoi` / `std::stod` argument parsing in `try/catch` and validate denominators (e.g., `distance > 0`).
   - Never use function-local `static` mutable state (breaks multi-entity/multi-scene behavior).
   - Pass entity lists by `const std::vector<Entity*>&`, never by value.
3. Wire dispatch in `src/EntityManager.cpp` and register the `.cpp` file in `BEngine.cbp` / `CMakeLists.txt`.

## Mode B — Implementing v2.0 Typed ECS Components & Systems (Milestone M3+)
Consult [component-system-templates.md](./references/component-system-templates.md) for C++17 boilerplate.

1. **Define Data Component (`include/BEngine/ECS/Components.h`):**
   - Plain C++17 `struct` with default member initializers (no virtual methods, no string arguments).
2. **Implement System (`include/BEngine/ECS/` or `Physics/`):**
   - Inherit from `bengine::ecs::ISystem` and implement `void FixedUpdate(World& world, float fixedDt) override`.
   - Scale all integration by `fixedDt` (`position += velocity * fixedDt`, exponential drag `std::exp(-drag * fixedDt)`).
   - Keep rendering strictly inside `RenderSystem::Render(World&, sf::RenderTarget&, float alpha)` using `prevPosition` interpolation.
3. **Register System Order in Scene `World`:**
   1. `PlayerControlSystem` & `DraggableSystem`
   2. `PhysicsSystem`
   3. `CollisionSystem` (Spatial Grid broadphase + AABB/Circle/SAT narrowphase + MTV resolution + `EventBus::Publish<CollisionEvent>`)
   4. `BoundarySystem` (`ScreenWrap`, `GridSnap`)
   5. `AnimationSystem` & `RenderSystem`
4. **Add Prefab Deserializer (`PrefabLoader`):**
   - Map JSON component keys to typed struct fields once at load time (zero per-frame string parsing).
5. **Write Headless Unit Tests (`tests/test_ecs.cpp` / `tests/test_collision.cpp`):**
   - Test fixed-`dt` determinism, entity destruction/generational invalidation, and MTV overlap separation.
