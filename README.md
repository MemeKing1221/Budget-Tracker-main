# Budget-Tracker
A very simple and quick budget tracker that can run in the terminal

The project is built with CMake and C++17.

> **Status:** Currently unfinished but mostly everything should work.

## Build

With CMake 3.15 or newer and a C++17 compiler installed, run these commands from the project folder:

```sh
cmake -S . -B build
cmake --build build --config Debug --target BudgetCalculator
```

With the Visual Studio generator, the executable is `build/Debug/BudgetCalculator.exe`. Other generators may place it directly in `build/`.

### Using VS Code
In VS Code, use the CMake Tools extension to configure the project, then choose **CMake: Build BudgetCalculator** to build it. The Run and Debug configuration launches that CMake target.
