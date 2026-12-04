# Plano de Melhorias e Roadmap — BEngine v1.0 → v2.0

> **Baseline Inicial:** BEngine v1.0  
> **Estado Atual (`features`):** Marco M0 concluído (**v1.1**, commits `00d91c4..f5a0b64`) — Próximo: **Marco M1**  
> **Arquitetura Alvo:** [ARCHITECTURE_V2.md](./ARCHITECTURE_V2.md)  
> **Estratégia:** Evolução incremental (*Strangler Fig*) em 6 marcos (`M0`–`M5`), mantendo o projeto compilável a cada etapa.

---

## 1. Diagnóstico Técnico da BEngine v1.0

Uma auditoria completa de todos os arquivos em `include/`, `src/` e `BEngine.cbp` identificou os defeitos e gargalos arquiteturais abaixo.

### 1.1 Matriz de Defeitos e Dívida Técnica (v1.0)

| Severidade | Módulo / Arquivo | Defeito / Problema Identificado | Impacto | Marco Alvo | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Crítico (Crash/UB)** | `src/StateMachine.cpp:17-19` | `if (states.empty()) { states.top()->Resume(); }` — condição invertida; chama `top()` em pilha vazia. | *Segmentation fault* imediato ao remover o último estado. | **M0** | ✅ Resolvido (M0) |
| **Crítico (UB)** | `include/StateMachine.h:26-28` | `isRemoving`, `isAdding`, `isReplacing` sem inicialização padrão (`= false`). | Comportamento indefinido no primeiro `ProcessStateChanges()`. | **M0** | ✅ Resolvido (M0) |
| **Crítico (Leak)** | `include/Engine.h:23-32`, `src/Engine.cpp:170` | Ciclo de referência `std::shared_ptr<GameData>` via `StateMachine`/`SplashState` impedindo `~GameData()` ao encerrar (identificado na auditoria M0). | Vazamento completo de `GameData` e estados no shutdown. | **M0** | ✅ Resolvido (`StateMachine::Clear()`) |
| **Crítico (UB)** | `src/Engine.cpp:118-126` | `frameTime` usado em `UpdateEngineInfo(frameTime)` antes de ser calculado na linha 131. | Leitura de lixo de memória e cálculo de FPS inválido no frame 1. | **M0** | ✅ Resolvido (M0) |
| **Crítico (Crash)** | `src/AssetManager.cpp:84` | `GetAnimation()` busca `_textures.at("Missing")` (M maiúsculo), mas o construtor carrega `"missing"`. | Exceção `std::out_of_range` não tratada se faltar frame. | **M0** | ✅ Resolvido (M0) |
| **Crítico (UB)** | `src/AssetManager.cpp:179-188` | `CheckContent()` não possui `return false;` quando `type != "texture"`. | Comportamento indefinido em C++. | **M0** | ✅ Resolvido (M0) |
| **Crítico (UAF)** | `include/States/SplashState.h`, `src/States/SplashState.cpp` | `SplashState` armazenava `Entity` por valor e passava `&entity` para `data->entities` global. | *Use-After-Free* ao trocar ou desempilhar `SplashState`. | **M0 / M3** | 🟡 Estabilizado M0 (RAII) / Alvo M3 (`ecs::World`) |
| **Crítico (Leak/UB)** | `include/GUI/UI.h`, `src/GUI/GUIManager.cpp` | `UI::BaseEntity` sem destrutor virtual; `Remove()`/`Reset()` vazavam ponteiros crus; `Set()` usava `elements[name]`; `getReturn()` sem fallback. | Vazamento de memória, crash por ponteiro nulo e UB. | **M0 / M4** | 🟡 Estabilizado M0 (`unique_ptr`) / Alvo M4 (`UIScene`) |
| **Crítico (UB/Bug)** | `include/GUI/Button.h`, `src/GUI/Button.cpp` | `visible` e `clicked` não inicializados; quando `!visible`, movia o botão permanentemente para `(-1000, -1000)`. | Botão invisível aleatoriamente e posição original perdida. | **M0 / M4** | 🟡 Estabilizado M0 / Alvo M4 (`UIButton`) |
| **Crítico (Crash)** | `src/Components/SnapToGrid.cpp`, `Bullet.cpp` | `stoi`/`stod` sem `try/catch` e divisão por `distance` sem verificar `distance <= 0`. | Crash por exceção ou divisão por zero. | **M0 / M3** | 🟡 Estabilizado M0 / Alvo M3 (ECS tipado) |
| **Alto (Arquitetura)** | `src/Engine.cpp:140-154`, `src/EntityManager.cpp` | `EntityManager::Update` roda **fora** do loop `while (accumulator >= dt)`, mistura física e `window.draw`, trunca velocidade com `(int)(vel/2)` e faz parsing de string (`stod`/`substr`) todo frame. | Física dependente de FPS, velocidades `< 2` zeradas e alto custo de CPU. | **M1 / M3** | ⏳ Pendente (M1/M3) |
| **Alto (Arquitetura)** | `src/Engine.cpp:86-105` | `GlobalWindowEvents()` consome todos os eventos de `pollEvent`, sobrescreve `GUIview = getDefaultView()` a cada frame e deixa `CorrectUIScale` sem implementação (`worldView` inicializado no M0). | Estados/Input não recebem eventos discretos e resize de UI quebra. | **M2** | ⏳ Pendente (M2) |
| **Alto (Arquitetura)** | `src/main.cpp`, `src/Engine.cpp` | `Engine()` chama `this->Run()` dentro do próprio construtor. | Impossível injetar estados, configurar testes ou separar init de execução. | **M1** | ⏳ Pendente (M1) |
| **Alto (Recursos)** | `include/AssetManager.h:43`, `src/AssetManager.cpp:53-75` | Um único `sf::Sound sound;` (monofônico, sem `sf::Music`) e `LoadAnimation` cria 1 `sf::Texture` por frame. | Novos sons cortam os anteriores; desperdício de VRAM e trocas de textura. | **M2** | ⏳ Pendente (M2) |
| **Alto (Performance)** | `src/Components/Solid.cpp`, `include/Collision.h` | `Solid` agora usa `const&` (M0), mas mantém $O(N^2)$ zerando velocidade após sobreposição (grudando objetos); `Collision.cpp` (SAT/Circle) não é usado. | Colisão travada, gargalo $O(N^2)$ e biblioteca de colisão ociosa. | **M3** | ⏳ Pendente (M3) |
| **Médio (Incompleto)** | `include/GUI/Bar.h`, `Hotbar.h`, `UI_Assembler.h` | `Bar` e `Hotbar` não implementam a assinatura virtual de `UI::BaseEntity` (`Bar::Return`, `Hotbar::actualSelected` e `Text` estabilizados no M0); `UI_Assembler` é vazio. | Metade do subsistema de GUI está inoperante. | **M4** | ⏳ Pendente (M4) |
| **Médio (Incompleto)** | `src/Components/Rotate.cpp`, `Draggable.cpp` | `Rotate` `"gradually"` é stub vazio e `Draggable` usa `static` global (`Movement` `"wasd"`, `GetVelocityAngle` `atan2` e `RemoveComponent` corrigidos no M0). | Comportamentos de gameplay incompletos ou globais. | **M3** | ⏳ Pendente (M3) |
| **Médio (Logging)** | `src/Log.cpp` | Acumula logs em `std::vector` global e só grava `log.txt` ao encerrar `main()`. | Em caso de crash, o arquivo de log fica vazio/desatualizado. | **M1** | ⏳ Pendente (M1) |
| **Baixo (Higiene/Port.)** | `Database.*`, `Game.*`, `src/Components/`, `main.cpp`, headers, `BEngine.cbp` | Órfãos removidos, `using namespace std;` removido, `#include "Log.h"` padronizado, `#ifdef _WIN32` aplicado, `src/Components/` renomeado e `-std=c++17` em `BEngine.cbp` (CMake + remoção das DLLs pendentes no M1). | Portabilidade base restaurada; falta migrar build para CMake. | **M0 / M1** | 🟡 Higiene M0 Concluída / CMake no M1 |

---

## 2. Roadmap Faseado de Evolução (v1.0 → v2.0)

```mermaid
flowchart LR
    M0["M0: Estabilizacao Critica (v1.1 - Concluido)"]
    M1["M1: CMake, Core & Logger (v1.2 - Proximo)"]
    M2["M2: Events, Input, Camera & Audio (v1.5)"]
    M3["M3: ECS Tipado, Fisica & Colisao (v1.8)"]
    M4["M4: GUI Retida & UIAssembler (v1.9)"]
    M5["M5: Prefabs, Debug, CI & Release (v2.0)"]

    M0 --> M1 --> M2 --> M3 --> M4 --> M5
```

### Marco M0 — Estabilização Crítica e Higiene do Repositório (v1.1) — ✅ CONCLUÍDO
> **Commits (`features`):** `00d91c4..f5a0b64` | **Gates:** `verify_repo_health.ps1 -Strict` (`0` alertas) + `bengine-auditor` (`PASS`)

**Objetivo:** Eliminar todos os bugs de crash/UB da v1.0 e limpar a árvore de código antes de qualquer refatoração estrutural.
- [x] Corrigir `StateMachine.cpp` (`!states.empty()`, flags reentrantes, `Clear()` quebrando ciclo de `std::shared_ptr<GameData>`) e inicializar `isRemoving`, `isAdding`, `isReplacing = false` em `StateMachine.h`; adicionar `virtual ~State() = default;`.
- [x] Inicializar `frameTime = 0.0f` em `Engine.cpp`, inicializar `worldView`/`GUIview`, reordenar destruição de `GameData` e aplicar `title` (`"BEngine 1.1"`) na criação da janela.
- [x] Corrigir `_textures.at("missing")` em `AssetManager.cpp` e adicionar `return false;` em `AssetManager::CheckContent`.
- [x] Adicionar `virtual ~BaseEntity() = default;` em `UI.h`, migrar `GUIManager::elements` para `std::unique_ptr<UI::BaseEntity>`, usar `find()` em `Set()`/`getReturn()`, e inicializar `visible = true; clicked = false;` em `UI::Button` (sem mover para `(-1000, -1000)`).
- [x] Eliminar UAF em `SplashState` via `EntityManager::CreateEntity`/`RemoveEntity` e proteger `SnapToGrid.cpp`/`Bullet.cpp` contra `stoi`/`stod` inválido e `distance <= 0`.
- [x] Remover `using namespace std;` de `AssetManager.h`, `Entity.h`, `Components.h`, `GUIManager.h` e `Button.h`, qualificando `std::` e adicionando includes diretos (`<cstddef>`, `<exception>`, `<utility>`).
- [x] Padronizar `#include "Log.h"` em todos os arquivos e envolver `<windows.h>` em `src/main.cpp` com `#ifdef _WIN32`.
- [x] Remover arquivos órfãos (`Database.*`, `Game.*`), renomear `src/Entity Components/` para `src/Components/`, adicionar `-std=c++17` em `BEngine.cbp` e atualizar `.gitignore` (`log.txt`, `bin/`, `obj/`, `build/`, `[Dd]esktop.ini`).

### Marco M1 — Modernização de Build, Runtime e Diagnóstico (v1.2)
**Objetivo:** Estabelecer fundação moderna de compilação, testes e ciclo de vida da engine.
- Criar `CMakeLists.txt` (C++17, `-Wall -Wextra -Wpedantic` / `/W4`) com três alvos: `bengine_core` (static lib), `bengine_sandbox` (executável) e `bengine_tests` (Catch2 + CTest).
- Configurar cópia automática pós-build das DLLs SFML/OpenAL e `resources/` no Windows.
- Separar `Engine::Init()`, `Engine::PushInitialState(...)`, `Engine::Run()` e `Engine::Shutdown()` (removendo `Run()` do construtor) e introduzir `EngineContext`.
- Implementar `bengine::Logger` (níveis `Trace`..`Fatal`, timestamps, gravação imediata em disco com *flush* em `Warn`/`Error`/`Fatal`) e `EngineConfig` tipado.
- Adicionar primeiros testes headless (`StateMachine` push/pop/replace e `EngineConfig` parser).

### Marco M2 — EventBus, Input Action Mapping, Câmera 2D e Áudio Polifônico (v1.5)
**Objetivo:** Corrigir pipeline de entrada, viewport/resize e recursos multimídia.
- Implementar `EventBus` tipado (assinatura/publicação desacoplada para eventos de janela, colisão e gameplay).
- Reformular `InputManager`: consumir `sf::Event` no loop único do `Engine`, rastrear `Pressed`/`Held`/`Released` para teclado e mouse, e oferecer Action Mapping (`BindAction("Jump", sf::Keyboard::Space)`).
- Criar `Camera2D` para `worldView` (inicializado com a resolução real, zoom, pan, follow suavizado e letterbox/aspect-ratio em `sf::Event::Resized`) e corrigir `uiView` sem sobrescrita por frame.
- Extrair `AudioManager` com pool de canais `sf::Sound` (16–32 vozes simultâneas) e suporte a `sf::Music` em streaming + volumes por canal.
- Estender `AssetManager` com `SpriteSheet` / `AnimationClip` (um único `sf::Texture` com frames `sf::IntRect`).

### Marco M3 — Novo ECS Tipado, Física Fixed-Timestep e Colisão MTV (v1.8)
**Objetivo:** Substituir o pseudo-ECS de strings por um ECS tipado, rápido e isolado por cena.
- Implementar `ecs::EntityID` (índice + geração), `ecs::SparseSet<T>` e `ecs::World` pertencente a cada `State` (encerrando ponteiros globais de `Entity*`).
- Migrar todos os 9 componentes da v1.0 para structs tipados e sistemas determinísticos dentro de `FixedUpdate(fixedDt)`:
  - `TransformComponent`, `RigidBody2DComponent` (integração `pos += vel * dt` e amortecimento exponencial `exp(-drag * dt)`), `RenderableComponent`, `AnimationComponent`, `ColliderComponent`.
  - Sistemas: `PlayerControlSystem` (com WASD/Arrows via Action Mapping), `RotateSystem` (incluindo rotação gradual interpolada), `DraggableSystem` (estado no componente/sistema, zero `static` global), `ProjectileSystem` (`Bullet`), `BoundarySystem` (`Wrap` e `SnapToGrid`), `PhysicsSystem`, `CollisionSystem` e `RenderSystem` (com ordenação por `zIndex` e interpolação `alpha`).
- Integrar `Collision.h/.cpp` (AABB, Circle e SAT OBB) em `CollisionSystem` com *broadphase* em grade espacial e resolução por **Minimum Translation Vector (MTV)** emitindo `CollisionEvent` no `EventBus`.
- Escrever suíte de testes unitários para ECS, física determinística e resolução de colisões.

### Marco M4 — GUI Retida v2.0 e `UIAssembler` (v1.9)
**Objetivo:** Entregar subsistema de interface completo, seguro e responsivo.
- Implementar `ui::UIWidget`, `ui::UIScene` (escopo por `State`, posse via `std::unique_ptr`), sistema de âncoras responsivas e `UIStyleSheet` (temas light/dark extensíveis).
- Completar e modernizar widgets:
  - `UIButton`: estados `Idle`/`Hover`/`Pressed`, callbacks `std::function<void()>`, visibilidade não-destrutiva.
  - `UILabel` (ex-`Text`): `SetText`, respeito a `visible`, fonte configurável real.
  - `UIProgressBar` (ex-`Bar`): atualização segura por `SetValue(float)` ou `std::function<float()>` (eliminando `int*`/`float*` crus).
  - `UIHotbar`: seleção por teclado/scroll/clique, ícones de slots e evento `onSelect`.
- Implementar `UIAssembler` como *builder* fluente/declarativo para montar telas e layouts (`StackLayout`, `Panel`).

### Marco M5 — Prefabs Data-Driven, Debug Overlay, CI e Release v2.0 (v2.0.0)
**Objetivo:** Fechar a experiência de desenvolvimento da v2.0 com produtividade, observabilidade e garantia contínua.
- Implementar `PrefabLoader` (carregamento de entidades/componentes a partir de JSON em `resources/prefabs/`, parseado apenas na carga).
- Criar `DebugOverlay` acionável por tecla (F3): gráfico/texto de FPS, frame time, contagem de entidades, visualização de hitboxes e vetores de velocidade.
- Construir demo completa em `sandbox/` exercitando múltiplos estados (`SplashState` → `MenuState` → `GameplayState` → `PauseState`), áudio polifônico, física, colisões e GUI.
- Configurar GitHub Actions (build + `ctest` em Windows e Linux), atualizar `readme.md` para **v2.0** e criar tag `v2.0.0`.

---

## 3. Matriz de Orquestração de Agentes e Skills (`.agents/`)

Cada marco do roadmap é executado de forma coordenada pelos agentes customizados e skills definidos em `.agents/`:

| Marco | Agente(s) Primário(s) | Skills Ativadas | Verificação / Gate |
| :--- | :--- | :--- | :--- |
| **M0 — Estabilização** | `build-and-qa-engineer`, `rendering-ui-specialist`, `ecs-physics-specialist` | `bug-and-memory-audit`, `cmake-build-and-test` | `bengine-auditor` + `verify_repo_health.ps1 -Strict` |
| **M1 — CMake & Core** | `bengine-architect`, `build-and-qa-engineer` | `cmake-build-and-test`, `v2-migration-playbook` | Build verde + `ctest` + revisão de `bengine-auditor` |
| **M2 — Events/Cam/Audio** | `rendering-ui-specialist`, `bengine-architect` | `asset-audio-pipeline`, `gui-and-state-builder` | Testes de `InputManager`/`Camera2D` + `bengine-auditor` |
| **M3 — ECS & Colisão** | `ecs-physics-specialist`, `bengine-architect` | `ecs-component-workflow`, `v2-migration-playbook` | Testes headless ECS/Física/MTV + `bengine-auditor` |
| **M4 — GUI Retida** | `rendering-ui-specialist` | `gui-and-state-builder` | Revisão de memória e resize + `bengine-auditor` |
| **M5 — Prefabs & Release** | `ecs-physics-specialist`, `rendering-ui-specialist`, `build-and-qa-engineer` | `v2-migration-playbook`, `cmake-build-and-test`, `bug-and-memory-audit` | CI verde + auditoria final `bengine-auditor` |

> **Dica de Fluxo no Antigravity:** Use `/plan` antes de iniciar cada marco, `/swarm` quando M2/M3/M4 tiverem módulos independentes em paralelo (ex.: `AudioManager` + `Camera2D` + `UIProgressBar`), `/boost` para algoritmos complexos de colisão SAT/MTV e `/teamwork` para executar múltiplos marcos de ponta a ponta.

---

## 4. Critérios de Aceite da Versão 2.0

1. **Zero Warnings Críticos:** Compilação limpa em C++17 com `-Wall -Wextra -Wpedantic` (GCC/Clang) e `/W4` (MSVC).
2. **Segurança de Memória:** Zero `new`/`delete` proprietários no núcleo, zero vazamentos ao alternar estados/UI e zero *Use-After-Free*.
3. **Performance no Hot-Path (60 FPS):** Zero chamadas a `std::stod`/`std::stoi`/`substr` ou cópias de `std::vector` por valor no loop de atualização.
4. **Cobertura de Testes Automatizados:** Testes headless em `ctest` cobrindo `StateMachine`, `EngineConfig`, `InputManager`, `ecs::World`, `PhysicsSystem`, `CollisionSystem` (AABB/Circle/MTV) e `AssetManager` fallbacks.
5. **Portabilidade Verificada:** Compilação e testes verdes tanto em Windows quanto em Linux.
