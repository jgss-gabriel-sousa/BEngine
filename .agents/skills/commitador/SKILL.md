---
name: commitador
description: >-
  Regras e procedimento para commits incrementais preventivos e push controlado na BEngine:
  divisão em unidades pequenas e verificáveis, validação C++/SFML e sincronização de build antes do commit,
  coordenação multi-agente no Git, mensagens Conventional Commits em inglês e confirmação obrigatória antes do git push.
  Ative sempre que for realizar commits, organizar progresso incremental ou executar git push.
---

# Instrução do Agente — Commits Incrementais Preventivos e Push Controlado (BEngine)

Problemas em C++/SFML devem ser detectados enquanto ainda são pequenos, baratos e fáceis de reverter. O agente deve trabalhar em incrementos curtos, validar cada etapa contra os gates da BEngine e manter o histórico Git local limpo e compilável — preservando a estratégia *Strangler Fig* de evolução da v1.0 para a v2.0.

Não acumule grandes alterações em um único commit monolítico ao final de um marco.

## 1. Commits Incrementais e Staging Explícito

Durante a execução de qualquer atividade:

- Divida o trabalho em unidades pequenas, coerentes e verificáveis (ex.: 1 correção de bug ou 1 módulo/componente por commit).
- Realize commits locais assim que uma unidade funcional estiver concluída e validada.
- Evite misturar alterações de naturezas diferentes no mesmo commit (ex.: não misture refatoração de ECS com ajustes de documentação ou GUI).
- **Staging explícito obrigatório:** nunca use `git add .` ou `git add -A` cegamente. Faça stage apenas dos arquivos da unidade atual (`git add include/... src/...`).
- **Renomeações no Windows (NTFS case-insensitive):** use sempre `git mv` explícito ao corrigir maiúsculas/minúsculas de arquivos/headers ou renomear pastas com espaço (ex.: `git mv "src/Entity Components" src/Components`).

Exemplos de granularidade na BEngine:

- Correção de um bug isolado (ex.: pilha vazia em `StateMachine.cpp`): um commit.
- Remoção de arquivos órfãos (`Database.*`, `Game.*`) + atualização do arquivo de projeto: um commit.
- Implementação de um novo sistema ECS ou widget de UI + seu teste unitário: um commit por etapa lógica.

## 2. Validação Pré-Commit Específica da BEngine

Antes de criar qualquer commit, verifique:

1. **Bloqueio de artefatos locais e sensíveis:** confirme que não há credenciais, tokens ou artefatos de build/runtime no stage:
   - Proibidos: `log.txt`, `desktop.ini`, `build/`, `bin/`, `obj/`, `*.o`, `*.obj`, `*.res`, `*.exe`, `*.depend`, `*.layout`, `sfml-*-d-2.dll`, `CMakeFiles/`, `Testing/`.
2. **Sincronia de build C++:** qualquer adição, remoção ou renomeação de `.cpp` ou `.h` deve atualizar `CMakeLists.txt` (e `BEngine.cbp` enquanto o suporte legado existir no M0) **no mesmo commit**, garantindo que o repositório nunca fique incompilável.
3. **Gates automatizados da engine:**
   - Execute o diagnóstico de higiene:
     ```powershell
     powershell -ExecutionPolicy Bypass -File .agents/skills/cmake-build-and-test/scripts/verify_repo_health.ps1
     ```
     *(Use `-Strict` após a conclusão do Marco M0.)*
   - Ao alterar código C++ com CMake configurado (M1+), compile e rode os testes headless antes de commitar:
     ```powershell
     cmake --build build --parallel
     ctest --test-dir build --output-on-failure
     ```
4. **Conferência final do diff:** revise `git status --short` e `git diff --staged` para confirmar que não há alterações acidentais ou fora de escopo.

Se alguma validação falhar, corrija antes do commit. Quando não for possível validar completamente (ex.: toolchain C++ ausente no ambiente), informe claramente ao usuário e registre a limitação antes de prosseguir.

## 3. Coordenação Multi-Agente e Sintaxe Windows PowerShell

- **Segurança em execuções paralelas:** quando múltiplos subagentes atuam em paralelo compartilhando o workspace (`Workspace: inherit`), **apenas o agente coordenador principal** (ou `build-and-qa-engineer` no fechamento de gate) deve executar `git add` / `git commit`, evitando conflitos de `.git/index.lock` e mistura de arquivos inacabados. Subagentes só devem commitar diretamente quando isolados em worktree própria (`Workspace: branch`).
- **Windows PowerShell 5.1:** não encadeie comandos Git com `&&` (inválido no PowerShell 5.1). Execute comandos em linhas separadas ou cheque `$LASTEXITCODE`:
  ```powershell
  git add include/StateMachine.h src/StateMachine.cpp
  if ($LASTEXITCODE -eq 0) {
      git commit -m "fix(states): guard empty stack before Resume"
  }
  ```
  Para mensagens com corpo descritivo, use múltiplos parâmetros `-m` em vez de quebras de linha literais em aspas.

## 4. Mensagens de Commit (Conventional Commits em Inglês)

Seguindo o histórico do repositório e `.agents/AGENTS.md`, todas as mensagens de commit da BEngine devem ser escritas em **inglês**, no formato `type(scope): summary`, no modo imperativo, com **até 50 caracteres idealmente (máximo 72)**.

- **Tipos aceitos:** `feat`, `fix`, `refactor`, `perf`, `test`, `docs`, `build`, `ci`, `chore`. *(Use `docs:`, não `doc:`.)*
- **Escopos recomendados:** `core`, `ecs`, `physics`, `ui`, `assets`, `audio`, `states`, `input`, `camera`, `build`, `docs`, `agents`.

Exemplos no contexto da BEngine:

- `fix(states): guard empty stack before Resume`
- `fix(assets): use lowercase missing fallback key`
- `refactor(ecs): replace string Gravity with typed system`
- `feat(audio): add polyphonic sf::Sound voice pool`
- `build(cmake): add bengine_core and bengine_tests targets`
- `test(physics): add fixed-timestep MTV collision tests`
- `docs(arch): document v2.0 Camera2D resize contract`
- `chore(agents): integrate commitador skill into workflow`

## 5. Sincronização Pós-Ciclo e Confirmação Obrigatória antes do `git push`

- **Análise pós-ciclo obrigatória:** ao concluir qualquer ciclo de desenvolvimento, lote de correções ou marco, **avalie sempre se os documentos e artefatos de referência precisam refletir as mudanças** (`docs/IMPROVEMENT_PLAN_V2.md`, `docs/ARCHITECTURE_V2.md`, `readme.md`, `.agents/AGENTS.md`, `.agents/README.md`, `.agents/skills/bug-and-memory-audit/references/v1-known-bugs-checklist.md` e eventuais artefatos/blueprints ativos na conversa). Caso algum caminho, contrato arquitetural, bug rastreado ou status de marco tenha mudado, atualize esses arquivos e registre o ajuste em commit atômico (`docs(...): ...` / `chore(agents): ...`) antes de encerrar o ciclo.
- **Nunca execute `git push` automaticamente** durante ou ao final de uma atividade.
- Conclua primeiro o desenvolvimento, os commits incrementais locais validados e a sincronização documental pós-ciclo.
- Em seguida, apresente o resumo dos commits prontos (`git log --oneline origin/<branch>..HEAD`) e **solicite confirmação explícita do usuário antes de executar `git push`**.

## 6. Segurança e Integridade do Histórico

- Nunca faça push de credenciais, tokens, senhas ou dados sensíveis.
- Nunca sobrescreva alterações de terceiros sem autorização.
- Não utilize `git push --force`, `git reset --hard` ou operações destrutivas sem necessidade explícita e confirmação do usuário.
- Não faça commit de código deliberadamente quebrado sem sinalização explícita e acordo do usuário.
- Não reescreva commits anteriores (`--amend`, `rebase`) apenas para cosmética de histórico, salvo quando solicitado.
