# C++ Custom Command Line Interpreter (CLI)

A command line interpreter implemented in C++. The project simulates a simple shell and supports command execution, file redirections (`<`, `>`, `>>`) and command pipelines (`|`).

Developed as a coursework project for the Object-Oriented Programming 1 (OOP1) course at the School of Electrical Engineering (ETF), University of Belgrade.

## Features

The interpreter works in an interactive read-execute loop and also supports batch execution from files.

### Supported Commands

- `echo [argument]`
- `prompt [argument]`
- `time`
- `date`
- `touch`
- `truncate`
- `rm`
- `wc -w/-c [argument]`
- `tr [argument] --what [with]`
- `head -n<count> [argument]`
- `batch filename`

### Redirections and Pipelines

- Input redirection: `<`
- Output redirection: `>`
- Append redirection: `>>`
- Command pipelines: `|`

## Design

### Command Hierarchy

All commands inherit from a common `Command` base class and implement their own execution logic.

### Stream Abstraction

Input and output are represented through abstract stream classes, allowing commands to work with console input, files, or other sources without changing their implementation.

### Parser

The parser validates command syntax, detects invalid expressions, and reports parsing errors.

## Technologies

- C++11 / C++14
- Object-oriented design
- Polymorphism
- Operator overloading
- Exception handling

## Build


