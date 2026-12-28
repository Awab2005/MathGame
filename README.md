# Math Game (C++)

A console-based math quiz game written in C++. The project was built as a practical exercise to apply programming concepts and a simple software development workflow.

## Features

- Choose the number of questions (1 to 10).
- Choose a question level: Easy, Mid, Hard, or Mix.
- Choose an operation: Addition, Subtraction, Multiplication, Division, or Mix.
- Generate random questions.
- Accept integer and decimal answers, including zero and negative values.
- Show whether each answer is correct and display the correct answer when needed.
- Display a final summary with the number of correct and wrong answers and the Pass/Fail result.

## Requirements

- A C++ compiler that supports C++11 or later.
- The current console commands for clearing the screen and changing colors are intended for Windows.

## Build

Using g++:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic MathGame.cpp -o MathGame
```

## Run

On Windows:

```bash
MathGame.exe
```

On Linux or macOS, the program may compile, but the Windows-specific `cls` and `color` commands will not work as intended.

## Project Structure

```text
Math-Game/
├── MathGame.cpp
└── README.md
```

## Concepts Applied

- Functions and function decomposition
- Structures (`struct`)
- Enumerations (`enum`)
- Arrays
- Random number generation
- References
- Conditional statements and loops
- Basic input/output

## Learning Context

This project was developed as a personal learning project while studying C++ and practicing the stages of a small software project: planning, design, development, and testing.
