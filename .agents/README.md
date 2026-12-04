# Ecossistema `.agents/` da BEngine

Este diretório concentra as customizações nativas do **Antigravity** para o desenvolvimento da **BEngine** (evolução da **v1.0** para a **v2.0**). Todos os arquivos aqui são descobertos automaticamente pelo Antigravity (App, IDE e CLI) quando este repositório está aberto.

## Estrutura

```text
.agents/
├── AGENTS.md                  # Contexto global sempre ativo (invariantes, mapa e roteamento)
├── README.md                  # Este guia (documentação para desenvolvedores)
├── rules/                     # Regras automáticas ativadas por padrão de arquivo (glob)
│   ├── cpp-memory-and-style.md
│   ├── sfml-rendering-and-loop.md
│   ├── ecs-and-gameplay.md
│   └── gui-and-build.md
├── agents/                    # Subagentes especialistas invocáveis via invoke_subagent ou /agents
│   ├── bengine-architect.md
│   ├── ecs-physics-specialist.md
│   ├── rendering-ui-specialist.md
│   ├── build-and-qa-engineer.md
│   └── bengine-auditor.md
└── skills/                    # Procedimentos sob demanda (runbooks, templates e scripts)
    ├── cmake-build-and-test/
    ├── ecs-component-workflow/
    ├── gui-and-state-builder/
    ├── asset-audio-pipeline/
    ├── bug-and-memory-audit/
    ├── v2-migration-playbook/
    └── commitador/
```

## Regras Automáticas (`.agents/rules/`)
Ativadas automaticamente conforme os arquivos manipulados:
- **`cpp-memory-and-style.md`**: Padrões C++17, RAII, destrutores virtuais, higiene de headers e portabilidade `#ifdef _WIN32`.
- **`sfml-rendering-and-loop.md`**: Loop único de `pollEvent`, fixed-timestep vs. renderização, `sf::View` em resize e estabilidade de `sf::Texture`/`sf::Font`.
- **`ecs-and-gameplay.md`**: Zero parsing de strings por frame, física escalada por `dt`, colisão MTV e isolamento de entidades por cena.
- **`gui-and-build.md`**: Posse `std::unique_ptr` na UI, visibilidade não-destrutiva, busca segura em mapas e sincronização `CMakeLists.txt` / `BEngine.cbp`.

## Subagentes Especializados (`.agents/agents/`)
- **`bengine-architect`** *(Somente leitura)*: Arquiteto de engine C++/SFML; projeta contratos de módulos e valida aderência a `docs/ARCHITECTURE_V2.md`.
- **`ecs-physics-specialist`**: Engenheiro de gameplay, ECS tipado (Sparse Set), física *fixed-timestep*, colisão SAT/AABB/Circle + MTV e prefabs JSON.
- **`rendering-ui-specialist`**: Engenheiro de renderização SFML, `Camera2D`, `AssetManager`, `AudioManager` polifônico, `StateMachine` e GUI retida (`UIWidget`/`UIAssembler`).
- **`build-and-qa-engineer`**: Engenheiro de toolchain CMake/MinGW/MSVC, empacotamento de DLLs SFML, testes headless Catch2/CTest e CI.
- **`bengine-auditor`** *(Somente leitura)*: Auditor adversarial de memória, UB, ponteiros pendentes, alocações no hot-path de 60 FPS e portabilidade.

## Skills Disponíveis (`.agents/skills/`)
- **`cmake-build-and-test`**: Build CMake/SFML, staging de DLLs no Windows, template de `CMakeLists.txt` e script de diagnóstico `scripts/verify_repo_health.ps1`.
- **`ecs-component-workflow`**: Fluxo completo para criar/migrar componentes e sistemas (v1.0 e v2.0) com templates C++17.
- **`gui-and-state-builder`**: Runbook para criar novos `State`s seguros e widgets `UIWidget` responsivos.
- **`asset-audio-pipeline`**: Gestão de texturas, animações por `SpriteSheet` (`sf::IntRect`), fontes, pool de `sf::Sound` e streaming `sf::Music`.
- **`bug-and-memory-audit`**: Auditoria estática em 7 pontos + checklist completo dos bugs conhecidos da v1.0.
- **`v2-migration-playbook`**: Roteiro operacional para executar os marcos `M0`–`M5` de `docs/IMPROVEMENT_PLAN_V2.md` sem quebrar a compilação.
- **`commitador`**: Procedimento para commits incrementais atômicos (Conventional Commits em inglês), validação pré-commit C++/SFML, segurança multi-agente no Git e confirmação obrigatória antes do `git push`.

## Como Começar na Prática
1. Execute o diagnóstico de saúde do repositório:
   ```powershell
   powershell -ExecutionPolicy Bypass -File .agents/skills/cmake-build-and-test/scripts/verify_repo_health.ps1
   ```
2. Peça ao agente principal para iniciar o **Marco M0** (usando `/plan` ou `/swarm` para paralelizar correções independentes) seguindo `docs/IMPROVEMENT_PLAN_V2.md`.
