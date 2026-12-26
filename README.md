# Convoy

[![ci](https://github.com/SachsA/Convoy/actions/workflows/ci.yml/badge.svg)](https://github.com/SachsA/Convoy/actions/workflows/ci.yml)

A small distributed simulation in C++20: separate programs that share the same
ground vehicles through [HLA](https://en.wikipedia.org/wiki/High_Level_Architecture)
(IEEE 1516-2010). A personal project to learn how simulators are made to work
together, and how that compares with multiplayer game netcode.

## Status

| Step | What it adds | |
| ---- | ------------ | - |
| 0 | Build, dependencies, CI, a program linked with an RTI | done |
| 1 | A first federation: join, publish, subscribe, synchronize | next |
| 2 | The RPR FOM, the standard object model for vehicles | |
| 3 | Dead reckoning and a live 2D map | |
| 4 | Vehicle behaviors and orders | |
| 5 | Time management | |
| 6 | Interoperability: another RTI, DIS | |

## Build

You need a C++20 compiler, CMake 3.23 or later and
[Conan 2](https://conan.io) (`conan profile detect` once if it is new to you).
Linux and macOS.

```bash
# Once: make the local OpenRTI recipe known to Conan
conan export conan/recipes/openrti --version 0.11.0-dev.20260108

# Dependencies (builds OpenRTI from source the first time, a few minutes)
conan install . -pr conan/profiles/convoy --build=missing

cmake --preset conan-release
cmake --build --preset conan-release
ctest --preset conan-release
```

Check which RTI the build is linked with:

```bash
./build/Release/apps/rti-info/rti-info
```

## Layout

| Path | Contents |
| ---- | -------- |
| `libs/hlacore` | Helpers on top of the HLA C++ API |
| `apps/rti-info` | Prints the RTI in use |
| `conan/recipes/openrti` | Conan recipe for [OpenRTI](https://sourceforge.net/projects/openrti/) |
| `docs/adr` | Architecture decisions, one file each |
