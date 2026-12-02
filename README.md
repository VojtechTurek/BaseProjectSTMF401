# BaseProjectSTMF401

Base project for **STM32F401RCT6** (STM32F401 Development Board V3.0) using
**CMake + Ninja + arm-none-eabi-gcc** and the STM32 LL drivers.

This repository is meant to be used as a **GitHub template**: every new board
project starts from here and lives in its own repository.

## Requirements

- VS Code with the **STM32Cube** extension (it brings the GCC toolchain, CMake,
  Ninja, OpenOCD/ST-LINK GDB servers)
- or the same tools installed manually and `arm-none-eabi-gcc` in `PATH`

`cmake/gcc-arm-none-eabi.cmake` also searches toolchains bundled with
STM32Cube for VS Code, STM32CubeIDE and Arm GNU Toolchain, so a missing `PATH`
entry is not fatal.

## Structure

```
Code/Base/               project sources, CMakeLists.txt, CMakePresets.json
  Inc/                   project headers (all subfolders are added automatically)
  Src/                   project sources (all *.c are added automatically)
  cmake/                 toolchain and generated CMake modules
  build/<preset>/        build output - NOT tracked by git
LL_LIBRARY/              CMSIS + STM32F4xx LL drivers
Documents/               datasheets, reference manuals
.vscode/settings.json    CMake Tools configuration
```

`cmake/target.cmake`, `cmake/flags.cmake` and `cmake/components.cmake` are
managed by the STM32Cube extension - they are regenerated when the project
configuration changes. Put your own settings into `CMakeLists.txt`.

`CMakeLists.txt` and `*.c/*.h` are **not** regenerated.

## Build

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

Output: `Code/Base/build/Debug/Base.elf` (plus `Base.map`).
`Release` preset works the same way and writes to `Code/Base/build/Release/`.

In VS Code use `CMake: Configure` / `CMake: Build` (F7) or the STM32Cube
extension. If the build directory does not exist yet, run
`CMake: Delete Cache and Reconfigure` first - `Build` alone needs an already
configured build tree.

## Creating a new project from this template

1. On GitHub: **Use this template** -> create a new repository.
2. Clone it locally.
3. Rename the project (case-sensitive):
   - `Code/Base` directory -> `Code/<NewName>`
   - `CMakeLists.txt`: `project(Base)` and `set(PROJECT_NAME Base)`
   - `project-description.json`: `"name"` and `"output_filename"`
   - `.vscode/settings.json`: `cmake.sourceDirectory`
4. Update the device if the board is different (regenerate the project with the
   STM32Cube extension, or edit `cmake/target.cmake`).
5. Delete `Code/<NewName>/build/` if it was copied.

## Pulling fixes from the base project

```powershell
git remote add base https://github.com/VojtechTurek/BaseProjectSTMF401.git
git fetch base
git cherry-pick <commit-from-base>
```

Changes under `Code/Base` are project specific; shared parts are
`LL_LIBRARY/`, `*.vscode*` and the `Code/Base/cmake` toolchain file.

## Notes

- `Code/*/build/` is ignored by git - never commit build artifacts.
- The linker script is `Code/Base/stm32f401xc_flash.ld`; it is copied into the
  build directory at configure time.
- `*.hex` / `*.bin` are not produced by default; add a `POST_BUILD` command with
  `${CMAKE_OBJCOPY}` if you need them.
