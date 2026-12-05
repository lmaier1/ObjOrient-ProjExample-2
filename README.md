# Super Space Exploration

## Project Overview

Super Space Exploration is a C++ command-line game in which players navigate space, explore planets, manage fuel consumption, engage in planetary battles, and upgrade their spacecraft. The objective is to acquire sufficiently powerful engine components to successfully travel to Utopia while maintaining enough fuel to survive.

The project was developed as part of CMSC 202 to demonstrate object-oriented programming principles, including inheritance, polymorphism, abstraction, encapsulation, and dynamic memory management.

## Game Features

- Exploration of 112 planets across three planet classifications: gas, mining, and enemy.
- Collection of 85 different spacecraft items and components.
- Randomized planetary travel, battle difficulty, and item rewards.
- Fuel consumption and resource management.
- Spacecraft customization through weapon, armor, and engine upgrades.
- Inventory management with a maximum capacity of 10 items.
- Tracking of previously defeated planets.
- Randomized engine requirements for reaching Utopia.
- Interactive command-line interface.
- External file processing for planet and item data.

## Technical Concepts

- Object-oriented programming (OOP)
- Inheritance and polymorphism
- Abstract base classes
- Virtual functions and destructors
- Operator overloading
- Dynamic memory allocation
- Pointers and object references
- Standard Template Library (STL) vectors
- File input and parsing
- Random number generation
- Modular program design

## Program Architecture

The program is organized into two primary inheritance hierarchies alongside classes responsible for game management and spacecraft functionality.

```text
Planet (Abstract Base Class)
├── Gas
├── Mining
└── Enemy

Item (Abstract Base Class)
├── Armor
├── Engine
└── Weapon

Game
└── Manages game operations

Ship
└── Manages spacecraft statistics and inventory
```

| Class | Responsibility |
|---|---|
| Game | Controls game initialization, menu navigation, planetary travel, and game progression. |
| Ship | Manages spacecraft inventory, fuel, attack, defense, and engine statistics. |
| Planet | Defines common planetary attributes and battle mechanics. |
| Gas | Represents gas planets. |
| Mining | Represents mining planets. |
| Enemy | Represents enemy planets. |
| Item | Defines common attributes and functionality for spacecraft components. |
| Armor | Represents components that contribute to spacecraft defense. |
| Engine | Represents components that contribute to spacecraft engine power. |
| Weapon | Represents components that contribute to spacecraft attack power. |

## Gameplay

The player begins with 100 units of fuel and basic armor, engine, and weapon components. Traveling between planets consumes five units of fuel. Successfully defeating planets provides additional fuel and opportunities to acquire new spacecraft components.

Players must balance offensive capabilities, defensive capabilities, fuel consumption, and engine development to survive and eventually reach Utopia.

### Main Menu

```text
Welcome to Super Space Exploration!
112 planets loaded.
85 items loaded.

What would you like to do?
1. Examine Items
2. Move
3. Attack Planet
4. Travel to Utopia
5. Check Stats
6. Quit
```

### Winning and Losing Conditions

The player wins by successfully traveling to Utopia with sufficient engine power. The required engine power is randomized between 30 and 50.

The player loses if their spacecraft runs out of fuel or attempts to travel to Utopia without sufficient engine power after meeting the minimum threshold for attempting the journey.

## Data Files

| File | Description |
|---|---|
| `proj4_items.txt` | Contains 85 spacecraft components, including their names, classifications, and values. |
| `proj4_planets.txt` | Contains 112 planets, including their names, classifications, and challenge levels. |
| `proj4_sample1.txt` | Contains sample gameplay output demonstrating the intended program functionality. |

## Runtime Environment and Execution Instructions

### Environment Requirements

- C++ compiler (GCC/g++)
- Linux, macOS, Windows Subsystem for Linux (WSL), or another compatible development environment
- GNU Make (optional, if a Makefile is provided)
- Complete source, header, and data files

### GitHub Codespaces (Recommended)

The completed project can be compiled and executed through GitHub Codespaces without installing additional software on a local machine.

1. Navigate to the GitHub repository.
2. Select the green **Code** button.
3. Select the **Codespaces** tab.
4. Select **Create codespace on main**.
5. Open the terminal once the environment has loaded.

### Compilation

Once all required implementation files have been restored, compile the project using:

```bash
g++ -Wall -g proj4.cpp Game.cpp Ship.cpp Planet.cpp Item.cpp Armor.cpp Engine.cpp Weapon.cpp Gas.cpp Mining.cpp Enemy.cpp -o proj4
```

If a compatible Makefile is provided, the project can alternatively be compiled using:

```bash
make
```

### Execution

Execute the compiled program using:

```bash
./proj4 proj4_items.txt proj4_planets.txt
```

Both data files must be supplied as command-line arguments.

## Project Status

This repository contains an archived, incomplete version of the original project. The class definitions, program entry point, partial implementation, input data, and sample gameplay output are preserved.

Additional implementation files and source code corrections are required before the project can be successfully compiled and executed.

## Academic Context
This project was originally developed as an undergraduate project to demonstrate object oriented programming principles including inheritance, polymorphism, abstraction, and dynamic memory management 
