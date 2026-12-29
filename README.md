# DIGI-LOGIC — Digital Logic Simulator

DIGI-LOGIC is a desktop learning tool built with **C++17 and Qt 6**. It helps students explore the behaviour of fundamental digital logic gates through an interactive interface, live output indicator, and automatically generated truth tables.

## Features

- Seven fundamental gates: AND, OR, NOT, NAND, NOR, XOR, and XNOR.
- Interactive binary input switches.
- Live HIGH/LOW output indication.
- Automatic truth-table generation for the selected gate.
- Save and load a gate setup as a JSON file.
- Dark desktop interface designed for an ECE learning workflow.

## Technology

- C++17
- Qt 6 Widgets
- CMake
- JSON for saving setup files

## Project structure

```text
DIGI-LOGIC/
├── CMakeLists.txt
├── README.md
├── LICENSE
├── .gitignore
├── docs/
│   ├── LOGIC_GATES.md
│   └── ROADMAP.md
└── src/
    ├── main.cpp
    ├── mainwindow.h
    ├── mainwindow.cpp
    ├── logicgate.h
    └── logicgate.cpp
```

## Build and run

1. Install Qt 6 with the Qt Widgets module, a compatible C++17 compiler, and CMake. Qt Creator is recommended for beginners.
2. Open this repository's `CMakeLists.txt` in Qt Creator.
3. Select a desktop kit that matches your installed compiler (for example, MinGW 64-bit or MSVC 64-bit on Windows).
4. Configure the project, then click **Build** and **Run**.

Alternatively, use a terminal with Qt and CMake available:

```bash
cmake -S . -B build
cmake --build build
```

Run the generated executable from the build directory. The exact executable location depends on your operating system and build configuration.

## How to use

1. Choose a gate from the **Select Logic Gate** list.
2. Toggle Input A and Input B between 0 and 1. The NOT gate uses Input A; Input B is ignored for NOT.
3. Read the live output: `1` means HIGH and `0` means LOW.
4. Select **Generate truth table** to display all input combinations for the selected gate.
5. Use **Save setup** or **Load setup** to store and reopen the selected gate and input values.

## Learning note

This first release is a **logic-gate simulator / gate laboratory**, not yet a free-form schematic editor. It evaluates one selected gate at a time. Drag-and-drop gate placement, wire routing, multi-gate circuit networks, and circuit-file interchange are planned enhancements.

## Educational use

This project is intended for learning and demonstration. Verify important circuit designs against course materials or a hardware implementation before using them in a real system.

## Contributing

Suggestions, bug reports, and improvements are welcome. Please open an issue describing the proposed change before submitting a major feature.
