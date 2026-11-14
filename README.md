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

# Executables land under build/Release/bin/, e.g.:
./build/Release/bin/UseCase1_BasicSelection
```

For a Debug build, pass `-s build_type=Debug`; executables then land under `build/Debug/bin/`.

### Conan profile

Builds use your default Conan profile. If you don't have one yet, create it with:

```bash
conan profile detect
```

## About the source code

The code is built with **GCC/Clang/MSVC** in order to address a wide range of applications.
