---
trigger: glob
globs: "*.h, *.hpp, *.cpp, *.inl"
description: "C++17 coding standards, RAII memory safety, header hygiene, and cross-platform portability rules for BEngine."
---

# BEngine C++17 & Memory Safety Rules

1. **Header Hygiene:**
   - Use `#pragma once` at the top of every header.
   - **Never** place `using namespace std;` (or any `using namespace`) in `.h` / `.hpp` files.
   - Match exact on-disk filename casing in `#include` directives (e.g., `#include "Log.h"`, never `#include "log.h"`).
   - Prefer forward declarations in headers when full SFML/module definitions are only needed in `.cpp` files.

2. **RAII & Polymorphic Ownership:**
   - Never introduce raw owning pointers (`new` / `delete`). Use `std::unique_ptr` for exclusive ownership, `std::shared_ptr` only when shared ownership is genuinely required, and references or non-owning handles (`EntityID`) for observers.
   - Every polymorphic base class (`State`, `UI::BaseEntity`, `UIWidget`, `ISystem`) MUST define `virtual ~ClassName() = default;`.
   - Always mark overridden virtual methods with `override`.

3. **Initialization & Control Flow Safety:**
   - Provide default member initializers for all primitive members (`bool isRemoving = false;`, `float frameTime = 0.0f;`, `bool visible = true;`).
   - Ensure every non-`void` function returns a value on all control paths (no missing `return` UB like v1.0 `AssetManager::CheckContent` or `GUIManager::getReturn`).
   - Never erase from a `std::vector` inside a forward index loop without adjusting the index or using the erase-remove idiom (`std::remove_if` / iterator `it = vec.erase(it)`).

4. **Cross-Platform Portability:**
   - Guard all Win32 headers and calls (`<windows.h>`, `ShowWindow`, `GetConsoleWindow`) inside `#ifdef _WIN32 ... #endif`.
   - Avoid spaces in new directory or source filenames.
   - Target clean compilation under C++17 with `-Wall -Wextra -Wpedantic` (GCC/Clang) or `/W4` (MSVC).
