# mumsh - A Simple Shell for ECE482

[![Build Status](https://img.shields.io/badge/build-passing-brightgreen)](https://focs.ji.sjtu.edu.cn/git/ece482/HeZhewen522370910184-p1)
[![License](https://img.shields.io/badge/license-MIT-blue)](https://focs.ji.sjtu.edu.cn/git/ece482/HeZhewen522370910184-p1)
[![Agile Development](https://img.shields.io/badge/development-agile-orange)](doc/agile_dev_doc.md)

`mumsh` is a minimalist shell implementation in C for the "Introduction to Operating Systems" (ECE482) course. The project focuses on getting familiar with system calls and implementing core shell functionalities in a Linux environment.

## Features

As per the project requirements, `mumsh` supports the following features:

*   **Command Parsing and Execution**: A read-parse-execute loop to run commands with arguments.
*   **I/O Redirection**:
    *   Output redirection (overwrite): `>`
    *   Output redirection (append): `>>`
    *   Input redirection: `<`
*   **Pipes**: Support for single and multi-level pipes (`|`) to chain commands.
*   **Built-in Commands**:
    *   `cd`: Change the current working directory.
    *   `pwd`: Print the current working directory.
    *   `exit`: Terminate the shell.
*   **Signal Handling**:
    *   `CTRL-C`: Interrupt running commands.
    *   `CTRL-D`: Exit the shell if the command line is empty.
*   **Background Jobs**: Run commands in the background using `&`.
*   **Job Control**: A `jobs` command to list background tasks.
*   **Error Handling**: Provides clear error messages for issues like command not found, file not found, or permission denied.

## Getting Started

These instructions will get you a copy of the project up and running on your local machine for development and testing purposes.

### Prerequisites

You need to have `make` and `clang-18` installed on your system.

### Building

To build the shell, clone the repository and run the `make` command:

```sh
git clone https://focs.ji.sjtu.edu.cn/git/ece482/HeZhewen522370910184-p1
cd HeZhewen522370910184-p1
make
```

This will generate the main executable `mumsh` in the root directory.

### Running

To start the shell, run the compiled executable:

```sh
./mumsh
```

The shell will display the `mumsh $ ` prompt and is ready to accept commands.

## Development and Testing

This project follows the agile development practices outlined in [doc/agile_dev_doc.md](doc/agile_dev_doc.md).

### Continuous Integration

Code quality and correctness are tested through Drone CI. Tests are triggered on commits with messages starting with the keyword `joj`.

### Building for Debugging

The `Makefile` includes targets for building the shell with various sanitizers to help with debugging:

*   **AddressSanitizer (ASan)**: For memory corruption bugs.
    ```sh
    make mumsh_asan
    ```
*   **UndefinedBehaviorSanitizer (UBSan)**: For undefined behavior.
    ```sh
    make mumsh_ubsan
    ```
*   **MemorySanitizer (MSan)**: For uninitialized memory reads.
    ```sh
    make mumsh_msan
    ```

### Cleaning

To remove all generated binaries and object files, run:

```sh
make clean
```