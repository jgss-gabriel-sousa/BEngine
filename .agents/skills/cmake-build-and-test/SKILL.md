---
name: cmake-build-and-test
description: >-
  Use this skill when configuring or migrating BEngine's build system (CMakeLists.txt or legacy BEngine.cbp),
  detecting Windows/Linux C++ toolchains, linking SFML 2.x, staging Windows runtime DLLs, running repository
  health diagnostics, or executing Catch2/CTest unit tests.
---

# BEngine CMake Build, Packaging & Test Workflow

## 1. Run Repository Health Diagnostics
Before changing build settings or starting a milestone, run the read-only PowerShell diagnostic script:

```powershell
powershell -ExecutionPolicy Bypass -File .agents/skills/cmake-build-and-test/scripts/verify_repo_health.ps1
```

Once Milestone M0 is complete, pass `-Strict` to fail on any header hygiene, include-casing, or orphan-file regression.

## 2. Configure & Build with CMake (Milestone M1+)
Use the reference blueprint in [cmake-template.md](./references/cmake-template.md) when creating or updating `CMakeLists.txt`.

1. **Detect toolchain:** Confirm `cmake` and a C++17 compiler (`g++`, `clang++`, or `cl`) are on `PATH`.
2. **Configure out-of-source build:**
   ```powershell
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DBENGINE_BUILD_TESTS=ON
   ```
   If SFML is installed in a custom SDK folder on Windows, pass `-DSFML_DIR="C:/path/to/SFML/lib/cmake/SFML"`.
3. **Compile all targets (`bengine_core`, `bengine_sandbox`, `bengine_tests`):**
   ```powershell
   cmake --build build --parallel
   ```
4. **Stage runtime assets on Windows:** Ensure the post-build step copies `openal32.dll`, `sfml-graphics-2.dll`, `sfml-audio-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`, `sfml-network-2.dll`, `config.cfg`, and `resources/` alongside the executable.

## 3. Maintain Legacy `BEngine.cbp` Parity (M0 Only)
While `BEngine.cbp` is still present during M0:
- Whenever adding, removing, or renaming `.h` / `.cpp` files, update the `<Unit filename="..." />` entries in `BEngine.cbp`.
- Remove `<Unit>` references to deleted orphan files (`Database.*`, `Game.*`) and update `src/Entity Components/` to `src/Components/` after renaming.

## 4. Run Headless Unit Tests & Validate
```powershell
ctest --test-dir build --output-on-failure
```

### Verification Checklist
- `cmake --build` finishes with exit code `0` and zero warnings on `-Wall -Wextra -Wpedantic` (or `/W4`).
- `ctest` passes 100% of headless unit tests without requiring a display window.
- `git status` confirms no `build/`, `bin/`, `obj/`, `*.res`, or `log.txt` files are staged.
