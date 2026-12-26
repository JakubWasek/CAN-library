# CAN Library (C++17 / CMake)

An embedded-friendly C++17 library for creating, validating, serializing, filtering, and transmitting CAN 2.0A / 2.0B and diagnostic (OBD-II / UDS) frames.

## Project Structure

- `include/canlib/` – header files (`.hpp`) with Doxygen documentation
- `src/` – source files (`.cpp`)
- `examples/main.cpp` – demo application showcasing the library features
- `docs/` – project report (`.pdf`)

## Class Hierarchy (3 Levels of Inheritance)

```text
CanMessage (abstract base class)
 └── DataCanMessage (CAN 2.0A, 11-bit ID)
      └── ExtendedDataCanMessage (CAN 2.0B, 29-bit ID)
           └── DiagnosticCanMessage (OBD-II / UDS diagnostic frame)
```

Additional components:
- `ICanTransceiver` – hardware abstraction interface (HAL) allowing different backends (e.g., virtual bus on PC or STM32 bxCAN)
- `VirtualCanBus` – in-memory CAN bus simulator with arbitration and filtering
- `CanFilter` – software acceptance filter (ID + bitmask)

## Building (CMake + Make)

### Windows (MinGW / MSYS2)
```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\can_demo.exe
```

### Linux / WSL
```bash
cmake -S . -B build -G "Unix Makefiles"
cmake --build build
./build/can_demo
```
