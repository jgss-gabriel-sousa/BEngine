# Plano Arquitetural — BEngine v2.0

> **Baseline Inicial:** BEngine v1.0  
> **Estado Atual (`features`):** v1.1 (Marco M0 concluído; próximo: Marco M1)  
> **Alvo:** BEngine v2.0 (C++17 + SFML 2.6, preparada para SFML 3.x)  
> **Escopo:** Evolução arquitetural preservando o DNA leve e didático da engine para jogos 2D e aplicações interativas.

---

## 1. Visão Geral e Princípios Arquiteturais

A **BEngine v1.0** estabeleceu os pilares básicos de uma engine 2D sobre SFML (`Engine`, `StateMachine`, `AssetManager`, `InputManager`, `EntityManager` e `GUIManager`), mas sofre de acoplamento global (`GameData` como *God Object*), componentes baseados em strings avaliadas a cada frame, física acoplada à taxa de renderização, gerenciamento manual de ponteiros crus e dependência exclusiva de Code::Blocks/Windows.

A **BEngine v2.0** reorganiza a engine sob seis princípios inegociáveis:

1. **Separação de Responsabilidades em Camadas:** Separação clara entre biblioteca núcleo (`bengine_core`), aplicação demonstrativa/sandbox (`bengine_sandbox`) e suíte de testes headless (`bengine_tests`).
2. **RAII Estrito e Semântica Clara de Posse:** Eliminação total de `new`/`delete` manuais e ponteiros crus proprietários. Posse expressa via `std::unique_ptr`, valores ou *handles* geracionais (`EntityID`).
3. **Isolamento de Estado por Cena (`State`):** Serviços globais residem em `EngineContext`; entidades (`ecs::World`) e interface (`ui::UIScene`) pertencem a cada `State`, eliminando *Use-After-Free* em transições de tela.
4. **Determinismo de Simulação vs. Renderização Pura:** Toda lógica física, de movimento e colisão executa dentro do acumulador de passo fixo (`FixedUpdate(fixedDt)`). `Draw(renderer, alpha)` é estritamente somente leitura e interpolado por `alpha`.
5. **Tipagem Estática no Hot-Path + Dados na Carga:** Componentes ECS são `struct`s C++17 tipados e contíguos em memória. Arquivos de prefab (JSON) são convertidos **uma única vez** no carregamento, eliminando `stod`/`stoi`/`substr` a 60 FPS.
6. **Portabilidade e Higiene C++17:** Build primário via CMake (Windows MinGW/MSVC e Linux GCC/Clang), headers sem `using namespace std;`, includes *case-sensitive* e código específico de SO isolado atrás de `#ifdef _WIN32`.

---

## 2. Arquitetura em Camadas (v2.0)

```mermaid
flowchart TD
    L5["Camada 5: UI Retida (UIScene, UIWidget, UIAssembler, UIStyleSheet)"]
    L4["Camada 4: Mundo e Gameplay (StateMachine, ecs::World, Systems, CollisionSystem, PrefabLoader)"]
    L3["Camada 3: Input e Camera (InputManager + ActionMap, Camera2D)"]
    L2["Camada 2: Recursos e Audio (AssetManager + SpriteSheet, AudioManager Polifonico)"]
    L1["Camada 1: Runtime e Servicos (Engine, EngineContext, EventBus, Time)"]
    L0["Camada 0: Plataforma e Diagnostico (CMake, PlatformWin32/Posix, EngineConfig, Logger)"]

    L5 --> L4
    L5 --> L3
    L5 --> L2
    L4 --> L3
    L4 --> L2
    L4 --> L1
    L3 --> L1
    L2 --> L0
    L1 --> L0
```

### Responsabilidade de Cada Camada

| Camada | Módulos Principais | Responsabilidade |
| :--- | :--- | :--- |
| **Camada 0 — Plataforma & Diagnóstico** | `CMakeLists.txt`, `Platform`, `EngineConfig`, `Logger` | Build multiplataforma, configuração tipada (`config.cfg`), logging estruturado com níveis (`Trace`..`Fatal`) e *flush* imediato em erros (sem perda em crash). |
| **Camada 1 — Runtime & Serviços** | `Engine`, `EngineContext`, `EventBus`, `Time` | Ciclo de vida desacoplado (`Init`, `Run`, `Shutdown`), injeção de serviços globais, barramento de eventos tipados e controle de acumulador `fixedDt` + `alpha`. |
| **Camada 2 — Recursos & Áudio** | `AssetManager`, `SpriteSheet`, `AnimationClip`, `AudioManager` | Carregamento sob demanda com *fallback* seguro (`"missing"`, `"arial"`), animações por atlas (`sf::IntRect`) e áudio polifônico (pool de 16–32 `sf::Sound` + streaming `sf::Music`). |
| **Camada 3 — Input & Câmera** | `InputManager`, `Camera2D` | Estados por frame (`Pressed`, `Held`, `Released`), mapeamento lógico de ações (`"MoveLeft"`, `"Fire"`), controle de `worldView` / `uiView` com letterbox e conversão `ScreenToWorld`. |
| **Camada 4 — Mundo & Gameplay** | `StateMachine`, `State`, `ecs::World`, `Systems`, `CollisionSystem`, `PrefabLoader` | Pilha de estados segura, registro ECS com `EntityID` geracional, pipeline ordenado de sistemas, detecção (Spatial Grid + AABB/Circle/SAT) e resolução MTV. |
| **Camada 5 — UI Retida** | `UIScene`, `UIWidget`, `UIAssembler`, `UIStyleSheet`, Widgets | Hierarquia de widgets com posse `std::unique_ptr`, âncoras responsivas, callbacks `std::function`, temas desacoplados e widgets completos (`UIButton`, `UILabel`, `UIProgressBar`, `UIHotbar`, `UIPanel`). |

---

## 3. Fluxo do Game Loop v2.0

Diferente da v1.0 — onde `EntityManager::Update` rodava fora do passo fixo e misturava simulação com `window.draw`, e `GlobalWindowEvents` descartava eventos — a v2.0 adota um loop determinístico com despacho único de eventos:

```mermaid
sequenceDiagram
    participant OS as "OS / SFML Window"
    participant Eng as "Engine::Run"
    participant Inp as "InputManager & EventBus"
    participant SM as "StateMachine"
    participant St as "Active State (World + UIScene)"
    participant Ren as "Renderer (Camera2D + uiView)"

    Eng->>Inp: "BeginFrame() (rotaciona estados Pressed/Released)"
    loop "Enquanto window.pollEvent(event)"
        OS-->>Eng: "sf::Event"
        Eng->>Inp: "ProcessEvent(event) / Publish"
        Eng->>Ren: "Se Resized: Camera2D::OnResize & uiView::OnResize"
        Eng->>St: "OnEvent(event) (UI consome antes do mundo)"
    end
    Eng->>SM: "ProcessStateChanges() (safe pop/push/replace)"
    loop "Enquanto accumulator >= fixedDt (1/60s)"
        Eng->>St: "FixedUpdate(fixedDt) -> World::FixedUpdate(fixedDt)"
        Note over St: "Control -> Physics -> Collision (MTV) -> Boundary"
    end
    Eng->>St: "Update(frameDt) -> UIScene::Update(frameDt) & Animation"
    Eng->>Ren: "alpha = accumulator / fixedDt"
    Ren->>OS: "clear() -> setView(worldView) -> World::Render(alpha)"
    Ren->>OS: "setView(uiView) -> UIScene::Render() -> display()"
```

---

## 4. Estrutura de Diretórios Alvo (v2.0)

```text
BEngine/
├── CMakeLists.txt
├── cmake/
│   └── Dependencies.cmake
├── include/
│   └── BEngine/
│       ├── Core/
│       │   ├── Engine.h
│       │   ├── EngineConfig.h
│       │   ├── EngineContext.h
│       │   ├── Logger.h
│       │   ├── Platform.h
│       │   └── Time.h
│       ├── Events/
│       │   └── EventBus.h
│       ├── Assets/
│       │   ├── AssetManager.h
│       │   └── SpriteSheet.h
│       ├── Audio/
│       │   └── AudioManager.h
│       ├── Input/
│       │   └── InputManager.h
│       ├── Graphics/
│       │   └── Camera2D.h
│       ├── States/
│       │   ├── State.h
│       │   └── StateMachine.h
│       ├── ECS/
│       │   ├── EntityID.h
│       │   ├── SparseSet.h
│       │   ├── World.h
│       │   ├── Components.h
│       │   ├── ISystem.h
│       │   └── PrefabLoader.h
│       ├── Physics/
│       │   ├── Collision.h
│       │   ├── CollisionSystem.h
│       │   └── PhysicsSystem.h
│       └── UI/
│           ├── UIWidget.h
│           ├── UIScene.h
│           ├── UIStyleSheet.h
│           ├── UIAssembler.h
│           ├── UIButton.h
│           ├── UILabel.h
│           ├── UIProgressBar.h
│           └── UIHotbar.h
├── src/                        # Espelha exatamente include/BEngine/
├── sandbox/                    # Executavel de demonstracao (SplashState, SandboxState)
├── tests/                      # Testes headless Catch2 / CTest
├── resources/                  # Textures, fonts, audios, prefabs
├── docs/                       # ARCHITECTURE_V2.md, IMPROVEMENT_PLAN_V2.md
└── .agents/                    # Regras, subagentes e skills Antigravity
```

---

## 5. Contratos de Código C++17 (Interfaces Alvo)

### 5.1 Runtime e `EngineContext` (`Core/Engine.h`, `Core/EngineContext.h`)

```cpp
#pragma once

#include <memory>
#include <string>
#include <SFML/Graphics/RenderWindow.hpp>

namespace bengine {

class AssetManager;
class AudioManager;
class InputManager;
class EventBus;
class StateMachine;
class State;

struct EngineConfig {
    std::string title = "BEngine 2.0";
    unsigned int width = 800;
    unsigned int height = 600;
    bool fullscreen = false;
    bool vsync = true;
    unsigned int targetFps = 60;
    float fixedTimestep = 1.0f / 60.0f;
};

struct EngineContext {
    sf::RenderWindow& window;
    AssetManager& assets;
    AudioManager& audio;
    InputManager& input;
    EventBus& events;
    StateMachine& states;
};

class Engine {
public:
    explicit Engine(const EngineConfig& config);
    ~Engine();

    bool Init();
    int Run();
    void RequestShutdown();

    void PushInitialState(std::unique_ptr<State> state);
    EngineContext& GetContext();

private:
    void ProcessEvents();
    void FixedUpdate(float fixedDt);
    void Update(float frameDt);
    void Render(float alpha);
};

} // namespace bengine
```

### 5.2 Estado Isolado por Cena (`States/State.h`)

```cpp
#pragma once

#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

namespace bengine {

struct EngineContext;

class State {
public:
    explicit State(EngineContext& ctx) : m_ctx(ctx) {}
    virtual ~State() = default;

    virtual void Init() = 0;
    virtual void OnEvent(const sf::Event& event) {}
    virtual void FixedUpdate(float fixedDt) = 0;
    virtual void Update(float frameDt) = 0;
    virtual void Draw(sf::RenderTarget& target, float alpha) = 0;

    virtual void Pause() {}
    virtual void Resume() {}

protected:
    EngineContext& m_ctx;
};

} // namespace bengine
```

### 5.3 ECS Tipado e Pipeline de Sistemas (`ECS/EntityID.h`, `ECS/Components.h`, `ECS/ISystem.h`)

```cpp
#pragma once

#include <cstdint>
#include <string>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

namespace bengine::ecs {

struct EntityID {
    std::uint32_t index = 0;
    std::uint32_t generation = 0;
    bool operator==(const EntityID& other) const = default;
};

struct TransformComponent {
    sf::Vector2f position{0.0f, 0.0f};
    sf::Vector2f prevPosition{0.0f, 0.0f};
    sf::Vector2f scale{1.0f, 1.0f};
    float rotationDeg = 0.0f;
};

struct RigidBody2DComponent {
    sf::Vector2f velocity{0.0f, 0.0f};
    sf::Vector2f acceleration{0.0f, 0.0f};
    float linearDrag = 0.0f;       // Amortecimento exponencial: v *= exp(-drag * dt)
    float gravityScale = 0.0f;
    float mass = 1.0f;
    bool isKinematic = false;
};

enum class ColliderShape : std::uint8_t { AABB, Circle, OBB };

struct ColliderComponent {
    ColliderShape shape = ColliderShape::AABB;
    sf::Vector2f halfExtents{16.0f, 16.0f};
    float radius = 16.0f;
    bool isTrigger = false;
    bool isSolid = true;
    std::uint32_t layer = 1u;
    std::uint32_t mask = 0xFFFFFFFFu;
};

struct RenderableComponent {
    std::string textureTag;
    sf::IntRect textureRect{};
    sf::Vector2f size{32.0f, 32.0f};
    sf::Color color = sf::Color::White;
    int zIndex = 0;
    bool visible = true;
};

class World;

class ISystem {
public:
    virtual ~ISystem() = default;
    virtual void FixedUpdate(World& world, float fixedDt) = 0;
};

} // namespace bengine::ecs
```

### 5.4 UI Retida e Segura (`UI/UIWidget.h`)

```cpp
#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Window/Event.hpp>

namespace bengine::ui {

enum class Anchor { TopLeft, TopCenter, TopRight, CenterLeft, Center, CenterRight, BottomLeft, BottomCenter, BottomRight };

class UIWidget {
public:
    virtual ~UIWidget() = default;

    virtual bool OnEvent(const sf::Event& event, const sf::Vector2f& mouseUiPos) { return false; }
    virtual void Update(float frameDt) = 0;
    virtual void Draw(sf::RenderTarget& target) const = 0;
    virtual void OnViewportResized(const sf::Vector2f& viewportSize) {}

    void SetVisible(bool visible) { m_visible = visible; }
    bool IsVisible() const { return m_visible; }
    void SetEnabled(bool enabled) { m_enabled = enabled; }
    bool IsEnabled() const { return m_enabled; }
    void SetAnchor(Anchor anchor) { m_anchor = anchor; }

protected:
    bool m_visible = true;
    bool m_enabled = true;
    Anchor m_anchor = Anchor::TopLeft;
};

} // namespace bengine::ui
```

---

## 6. Decisões Arquiteturais (ADRs)

| ADR | Decisão | Motivação | Consequências |
| :--- | :--- | :--- | :--- |
| **ADR-01** | **C++17 + CMake como build primário** | `BEngine.cbp` trava o projeto no Code::Blocks/Windows, sem alvo Debug nem testes automatizados. | Compilação reproduzível em Windows (MinGW/MSVC) e Linux (GCC/Clang); suporte nativo a Catch2/CTest e CI. |
| **ADR-02** | **ECS próprio baseado em Sparse Set + Prefabs JSON** | Substitui `vector<pair<string,string>>` sem impor dependências pesadas, mantendo o valor didático da engine. | Iteração cache-friendly em sistemas, zero parsing de string por frame e ergonomia data-driven na criação de entidades. |
| **ADR-03** | **`ecs::World` e `ui::UIScene` pertencem a cada `State`** | Na v1.0, `SplashState` registra `&entity` em `data->entities` global, gerando *Use-After-Free* ao sair do estado. | Limpeza determinística por RAII ao desempilhar estados; estados empilhados (ex.: PauseMenu) não corrompem o mundo abaixo. |
| **ADR-04** | **Separação estrita entre `FixedUpdate(fixedDt)` e `Draw(alpha)`** | Na v1.0, `EntityManager::Update` roda fora do loop `dt` e chama `window.draw`, acoplando física ao FPS. | Física independente de taxa de quadros, possibilidade de testes headless sem janela gráfica e renderização suave via interpolação. |
| **ADR-05** | **`AudioManager` dedicado com pool de `sf::Sound` + `sf::Music`** | `AssetManager` possuía um único `sf::Sound`, cortando qualquer som anterior ao tocar um novo efeito. | Suporte a múltiplos SFX simultâneos (polifonia) e trilhas musicais em streaming com controle independente de volume. |
