# Keyple C++ Examples

## Overview

This repository contains examples of use of all **Eclipse Keyple** Java components.

## Documentation & Contribution Guide

The full documentation, including the **user guide**, **download information** and **contribution guide**, is available on the Keyple website [keyple.org](https://keyple.org).

## Building with Conan

This repository consumes its keyple/keypop dependencies via [Conan](https://conan.io/) instead of `FetchContent`.
Unlike the library repos, this is a plain application (nothing to package/publish), so it's only built with
`conan build`, never packaged with `conan create`:

```bash
# Resolve dependencies, then configure and build every use case executable
conan build . --build=missing
```

Dependencies are shared libraries by default, so before running an executable you must load the run
environment Conan generated for it (it puts the dependencies' `.so`/`.dll` on
`LD_LIBRARY_PATH`/`PATH`) — otherwise it fails to start with a missing-library error:

- Linux/macOS:
  ```bash
  source build/Release/generators/conanrun.sh
  ./build/Release/bin/UseCase1_BasicSelection
  ```
- Windows (PowerShell):
  ```powershell
  & .\build\generators\conanrun.ps1
  .\build\bin\Release\UseCase1_BasicSelection.exe
  ```

For a Debug build, pass `-s build_type=Debug`; replace `Release` with `Debug` in the paths above.

Alternatively, build everything statically to get self-contained executables that need no run environment
at all:

```bash
conan build . -o "*:shared=False" --build=missing
```

### Conan profile

Builds use your default Conan profile. If you don't have one yet, create it with:

```bash
conan profile detect
```

## About the source code

The code is built with **GCC/Clang/MSVC** in order to address a wide range of applications.
