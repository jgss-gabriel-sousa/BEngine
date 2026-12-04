# Reference: BEngine v2.0 State & UIWidget Templates

## 1. Scene-Scoped State (`include/BEngine/States/GameplayState.h`)

```cpp
#pragma once

#include "BEngine/States/State.h"
#include "BEngine/ECS/World.h"
#include "BEngine/UI/UIScene.h"

namespace bengine {

class GameplayState final : public State {
public:
    explicit GameplayState(EngineContext& ctx);
    ~GameplayState() override = default;

    void Init() override;
    void OnEvent(const sf::Event& event) override;
    void FixedUpdate(float fixedDt) override;
    void Update(float frameDt) override;
    void Draw(sf::RenderTarget& target, float alpha) override;

private:
    ecs::World m_world;
    ui::UIScene m_ui;
};

} // namespace bengine
```

## 2. Safe `UIProgressBar` Widget (Replaces Raw-Pointer `UI::Bar`)

```cpp
#pragma once

#include <algorithm>
#include <functional>
#include <SFML/Graphics/RectangleShape.hpp>
#include "BEngine/UI/UIWidget.h"

namespace bengine::ui {

class UIProgressBar final : public UIWidget {
public:
    UIProgressBar(sf::Vector2f position, sf::Vector2f size, sf::Color fillColor)
        : m_fullSize(size) {
        m_background.setPosition(position);
        m_background.setSize(size);
        m_background.setFillColor(sf::Color(30, 30, 30, 220));

        m_fill.setPosition(position);
        m_fill.setSize(size);
        m_fill.setFillColor(fillColor);
    }

    void SetValue(float normalized) {
        m_ratio = std::clamp(normalized, 0.0f, 1.0f);
        m_fill.setSize({m_fullSize.x * m_ratio, m_fullSize.y});
    }

    void BindValueProvider(std::function<float()> provider) {
        m_provider = std::move(provider);
    }

    void Update(float /*frameDt*/) override {
        if (!m_visible) return;
        if (m_provider) {
            SetValue(m_provider());
        }
    }

    void Draw(sf::RenderTarget& target) const override {
        if (!m_visible) return;
        target.draw(m_background);
        target.draw(m_fill);
    }

private:
    sf::Vector2f m_fullSize;
    float m_ratio = 1.0f;
    sf::RectangleShape m_background;
    sf::RectangleShape m_fill;
    std::function<float()> m_provider;
};

} // namespace bengine::ui
```
