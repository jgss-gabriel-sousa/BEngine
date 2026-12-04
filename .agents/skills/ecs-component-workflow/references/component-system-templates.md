# Reference: BEngine v2.0 ECS Component, System & Prefab Templates

## 1. Typed Components (`include/BEngine/ECS/Components.h`)

```cpp
#pragma once

#include <cmath>
#include <SFML/System/Vector2.hpp>

namespace bengine::ecs {

struct TransformComponent {
    sf::Vector2f position{0.0f, 0.0f};
    sf::Vector2f prevPosition{0.0f, 0.0f};
    sf::Vector2f scale{1.0f, 1.0f};
    float rotationDeg = 0.0f;
};

struct RigidBody2DComponent {
    sf::Vector2f velocity{0.0f, 0.0f};
    sf::Vector2f acceleration{0.0f, 0.0f};
    float linearDrag = 0.0f;
    float gravityScale = 0.0f;
    bool isKinematic = false;
};

} // namespace bengine::ecs
```

## 2. Deterministic Fixed-Timestep System (`src/Physics/PhysicsSystem.cpp`)

```cpp
#include "BEngine/Physics/PhysicsSystem.h"
#include "BEngine/ECS/World.h"
#include "BEngine/ECS/Components.h"
#include <cmath>

namespace bengine::physics {

void PhysicsSystem::FixedUpdate(ecs::World& world, float fixedDt) {
    constexpr float kGravityAccel = 980.0f; // pixels/s^2

    world.Each<ecs::TransformComponent, ecs::RigidBody2DComponent>(
        [fixedDt](ecs::EntityID, ecs::TransformComponent& tf, ecs::RigidBody2DComponent& rb) {
            tf.prevPosition = tf.position;
            if (rb.isKinematic) {
                return;
            }

            rb.velocity.x += rb.acceleration.x * fixedDt;
            rb.velocity.y += (rb.acceleration.y + kGravityAccel * rb.gravityScale) * fixedDt;

            if (rb.linearDrag > 0.0f) {
                const float damping = std::exp(-rb.linearDrag * fixedDt);
                rb.velocity *= damping;
            }

            tf.position += rb.velocity * fixedDt;
            rb.acceleration = {0.0f, 0.0f};
        }
    );
}

} // namespace bengine::physics
```

## 3. Prefab JSON Binding (Parsed Once at Load Time)

```json
{
  "name": "player_box",
  "components": {
    "Transform": { "x": 200, "y": 150, "rotation": 0 },
    "RigidBody2D": { "linearDrag": 4.0, "gravityScale": 0.0 },
    "Collider": { "shape": "AABB", "halfW": 20, "halfH": 25, "solid": true },
    "Renderable": { "color": [0, 255, 0, 255], "width": 40, "height": 50, "zIndex": 1 }
  }
}
```
