# IoT Solar Monitor Aurora
An ESP01/Rock4Pi project for monitoring an ABB PowerOne Aurora.

### Project Setup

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

### Build

After cloning the repository, clone/initiate libabbaurora submodule.

    git submodule update --init --recursive

Using cmake:

    cmake -S . -B build # configure and generate
    cmake --build build # compile
