# IoT Solar Monitor Aurora
An ESP01/Rock4Pi project for monitoring an ABB PowerOne Aurora.

### Project Setup

##### Submodules
We utilise the `libabbaurora` submodule. After cloning the repository, initiate submodules:

    git submodule update --init --recursive

##### Pre-commit Tools
This project uses pre-commit hooks to ensure code linting/consistency.
To install the pre-commit hooks, use:

    pre-commit install

The hooks are
- `clang-tidy` (from LLVM)
- `cppcheck`
- `doxygen-check` (from Doxygen)

To build `compile_commands.json` for `clang-tidy`, run

    platformio run -t compiledb

##### Linux

Required libraries:

    cmake
    build-essential
    libgpiod-dev

### Build
Using cmake:

    cmake -S . -B build # configure and generate
    cmake --build build # compile
