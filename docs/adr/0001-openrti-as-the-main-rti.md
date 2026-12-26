# 1. OpenRTI as the main RTI

Date: 2026-12-26. Status: accepted.

## Context

An HLA federation needs a run-time infrastructure (RTI). The federates are
written against the standard IEEE 1516-2010 C++ API, so the RTI is a library
to link with, not a design choice that leaks into the code. It still has to
build on Linux and macOS, run in CI, and be free to use in a public repository.

## Decision

OpenRTI, built from source by a local Conan recipe (`conan/recipes/openrti`).

- It is C++, has no dependency beyond the compiler, and is offered under the
  LGPL or the MPL 2.0.
- The recipe pins a commit of the 0.11.0 development branch. The last release
  (0.10.0, 2022) asks for a minimum CMake version that CMake 4 rejects.
- Only the IEEE 1516-2010 API is built: no HLA 1.3, no 1516-2000, no Python.
- It is a shared library, `librti1516e`, the name every vendor uses.

Commercial RTIs come with licences that rule out committing them or running
them in public CI. One can still be used locally to check that nothing here
depends on OpenRTI.

## Consequences

- OpenRTI labels its 1516-2010 interface experimental. Services may be missing
  or behave differently from the standard: anything surprising gets a test.
- Everything that links the RTI must be compiled as C++17 or later. The API
  headers switch from `std::auto_ptr` to `std::unique_ptr` at that point.
- The first dependency build takes a few minutes. CI caches the result.
