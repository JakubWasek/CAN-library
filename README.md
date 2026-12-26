# CAN Library (C++17 / CMake)

Biblioteka C++ do przetwarzania, walidacji, filtrowania i nadawania ramek protokołu CAN 2.0A / 2.0B oraz ramek diagnostycznych (OBD-II / UDS).

## Struktura projektu

- `include/canlib/` – pliki nagłówkowe `.hpp` z dokumentacją Doxygen
- `src/` – implementacje `.cpp`
- `examples/main.cpp` – aplikacja demonstracyjna prezentująca działanie biblioteki
- `docs/` – miejsce na sprawozdanie `.pdf`

## Hierarchia klas (3 poziomy dziedziczenia)

```text
CanMessage (klasa abstrakcyjna)
 └── DataCanMessage (CAN 2.0A, ID 11-bit)
      └── ExtendedDataCanMessage (CAN 2.0B, ID 29-bit)
           └── DiagnosticCanMessage (ramka diagnostyczna OBD-II / UDS)
```

Dodatkowo:
- `ICanTransceiver` – interfejs warstwy sprzętowej (HAL), umożliwiający podpięcie np. STM32 bxCAN lub wirtualnej magistrali
- `VirtualCanBus` – symulator magistrali CAN w pamięci (do uruchamiania na PC)
- `CanFilter` – programowy filtr akceptacji ramek (ID + maska)

## Budowanie (CMake + Make)

### Windows (MinGW)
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
