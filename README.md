# Cuckoo Clock

An animated analog cuckoo clock built with C++17 and SFML 3. It displays local system time, swings two pendulums, opens a pair of small doors for the cuckoo, and plays synthesized sound effects.

## Features

- Hour, minute, and second hands driven by `std::chrono`.
- The cuckoo appears 30 seconds after startup and briefly at the start of each hour.
- Two pendulums swing continuously and meet during the hourly chime.
- Generated tick, cuckoo-call, and pendulum-bell sounds; no external sound files are needed.
- Keyboard controls for testing sounds and switching audio output devices.

## Requirements

- A C++17 compiler (GCC 9+, Clang 10+, or Visual Studio 2019+).
- CMake 3.16 or newer.
- SFML 3 with the Audio, Graphics, Window, and System modules.

Install SFML with your platform's package manager and ensure CMake can find its package configuration.

### Windows with MSYS2 MINGW64

In the **MSYS2 MINGW64** terminal, install SFML:

```bash
pacman -S mingw-w64-x86_64-sfml
```

Open the project folder in VS Code with the Microsoft **C/C++** and **CMake Tools** extensions installed. Run **CMake: Configure**, select the MSYS2 GCC compiler if prompted, then run **CMake: Build**. The included workspace settings configure Ninja and locate the MSYS2 SFML package.

Alternatively, build from PowerShell at the project root:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=C:/msys64/mingw64/bin/g++.exe -DSFML_DIR=C:/msys64/mingw64/lib/cmake/SFML
cmake --build build
.\build\cuckoo_clock.exe
```

### Other platforms

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/cuckoo_clock
```

With a multi-configuration generator on Windows, run `build\Release\cuckoo_clock.exe`. SFML shared libraries must be available beside the executable or on `PATH`.

## Controls

- `Esc` or close the window: exit.
- `T`: play a test clock tick.
- `Space`: play a test cuckoo call.
- `B`: play a test pendulum bell.
- `D`: switch to the next available audio output and play a test tick.

The clock prints the selected audio output in the launching terminal. At startup it plays a test tick; after 30 seconds the cuckoo performs a longer call. The shorter cuckoo call and pendulum bell occur at the start of each local hour.

## Design

- **Strategy:** `ClockRenderer` separates clock behavior from the SFML drawing implementation.
- **Template:** `BasicClock<Renderer, Source>` binds a renderer and time source at compile time.
- **Polymorphism:** `ClockHand` defines the common interface for the hour, minute, and second hands.
- **State:** `CuckooBird` moves through hidden, emerging, calling, and returning states.
- **Dependency injection:** `SystemTimeSource` can be replaced with another time source.

## Project layout

```text
include/cuckoo_clock/   Clock, time, hand, pendulum, and audio interfaces
src/                   Implementations and application entry point
```

## License

MIT. See [LICENSE](LICENSE).

