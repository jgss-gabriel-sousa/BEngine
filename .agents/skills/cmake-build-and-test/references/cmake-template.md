# Reference: BEngine v2.0 `CMakeLists.txt` Blueprint

Use this template in Milestone M1 when introducing CMake alongside or replacing `BEngine.cbp`.

```cmake
cmake_minimum_required(VERSION 3.20)
project(BEngine VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BENGINE_BUILD_SANDBOX "Build the BEngine sandbox executable" ON)
option(BENGINE_BUILD_TESTS "Build headless unit tests with Catch2" ON)

find_package(SFML 2.5 COMPONENTS graphics audio window system network REQUIRED)

# --- Core Engine Static Library ---
add_library(bengine_core STATIC
    src/Engine.cpp
    src/StateMachine.cpp
    src/AssetManager.cpp
    src/InputManager.cpp
    src/Entity.cpp
    src/EntityManager.cpp
    src/Collision.cpp
    src/Log.cpp
    src/GUI/GUIManager.cpp
    src/GUI/Button.cpp
    src/GUI/Text.cpp
    src/GUI/Bar.cpp
    src/GUI/Hotbar.cpp
    src/GUI/UI_Assembler.cpp
    src/Components/Bullet.cpp
    src/Components/Debug.cpp
    src/Components/Draggable.cpp
    src/Components/Gravity.cpp
    src/Components/Movement.cpp
    src/Components/Rotate.cpp
    src/Components/SnapToGrid.cpp
    src/Components/Solid.cpp
    src/Components/Wrap.cpp
)

target_include_directories(bengine_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include/GUI
)

target_link_libraries(bengine_core PUBLIC
    sfml-graphics
    sfml-audio
    sfml-window
    sfml-system
    sfml-network
)

if(MSVC)
    target_compile_options(bengine_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(bengine_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

# --- Sandbox Executable ---
if(BENGINE_BUILD_SANDBOX)
    set(SANDBOX_SOURCES src/main.cpp src/States/SplashState.cpp)
    if(WIN32)
        list(APPEND SANDBOX_SOURCES icon.rc)
    endif()

    add_executable(bengine_sandbox ${SANDBOX_SOURCES})
    target_link_libraries(bengine_sandbox PRIVATE bengine_core)

    add_custom_command(TARGET bengine_sandbox POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/resources
            $<TARGET_FILE_DIR:bengine_sandbox>/resources
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_CURRENT_SOURCE_DIR}/config.cfg
            $<TARGET_FILE_DIR:bengine_sandbox>/config.cfg
    )

    if(WIN32)
        foreach(dll openal32.dll sfml-audio-2.dll sfml-graphics-2.dll sfml-network-2.dll sfml-system-2.dll sfml-window-2.dll)
            if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${dll}")
                add_custom_command(TARGET bengine_sandbox POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                        "${CMAKE_CURRENT_SOURCE_DIR}/${dll}"
                        "$<TARGET_FILE_DIR:bengine_sandbox>/${dll}"
                )
            endif()
        endforeach()
    endif()
endif()

# --- Headless Unit Tests ---
if(BENGINE_BUILD_TESTS)
    include(CTest)
    enable_testing()
    include(FetchContent)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.4
    )
    FetchContent_MakeAvailable(Catch2)

    add_executable(bengine_tests
        tests/test_state_machine.cpp
        tests/test_ecs.cpp
        tests/test_collision.cpp
    )
    target_link_libraries(bengine_tests PRIVATE bengine_core Catch2::Catch2WithMain)
    include(Catch)
    catch_discover_tests(bengine_tests)
endif()
```
