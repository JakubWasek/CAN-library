cmake_minimum_required(VERSION 3.16)

project(CanLibrary
    VERSION 0.1.0
    DESCRIPTION "Embedded-friendly C++ CAN frame processing library"
    LANGUAGES CXX
)

# Wymagamy standardu C++17 (pelna kompatybilnosc z PC i STM32 arm-none-eabi-g++)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generuj compile_commands.json dla IntelliSense / clangd w VS Code
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ==============================================================================
# Biblioteka statyczna: canlib
# ==============================================================================
add_library(canlib STATIC
    src/CanMessage.cpp
    src/DataCanMessage.cpp
    src/ExtendedDataCanMessage.cpp
    src/DiagnosticCanMessage.cpp
    src/CanFilter.cpp
    src/VirtualCanBus.cpp
)

target_include_directories(canlib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# Ostrzezenia kompilatora dla czystego kodu
if(MSVC)
    target_compile_options(canlib PRIVATE /W4)
else()
    target_compile_options(canlib PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ==============================================================================
# Aplikacja demonstracyjna (main.cpp)
# ==============================================================================
option(CANLIB_BUILD_EXAMPLES "Build example application (examples/main.cpp)" ON)

if(CANLIB_BUILD_EXAMPLES)
    add_executable(can_demo
        examples/main.cpp
    )

    target_link_libraries(can_demo
        PRIVATE
            canlib
    )

    if(MSVC)
        target_compile_options(can_demo PRIVATE /W4)
    else()
        target_compile_options(can_demo PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()
