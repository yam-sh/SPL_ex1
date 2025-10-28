# SPL – Assignment 1: Reconstruction Simulation

This project was developed as part of the Systems Programming (SPL) course at Ben-Gurion University.  

It implements a **Reconstruction Simulation System** designed to evaluate and manage post-war reconstruction plans across different settlements in the fictional land of SPLand.  
The system follows an object-oriented design in C++ and emphasizes memory management, efficient resource handling, and use of the **Rule of 5**.

---

## Project Overview

The simulation models the rebuilding of settlements after a long war, each governed by its own reconstruction **plan** and **strategy**.  
Using a configuration file, the system initializes settlements, facilities, and reconstruction plans, then allows interactive simulation steps through user-defined actions.

### Main Components
- **Simulation Engine** — manages settlements, plans, facilities, and executed actions.
- **Settlement** — represents a city, village, or metropolis with different construction limits.
- **Plan** — manages reconstruction within a settlement based on a defined **selection policy**.
- **Facilities** — buildings or infrastructure contributing to life quality, economy, or sustainability.
- **Actions** — user commands that modify or advance the simulation (e.g., `plan`, `step`, `facility`, `close`, `backup`, `restore`).

---

## Features
- Fully object-oriented C++ architecture
- Dynamic creation and tracking of:
  - **Settlements** (Village, City, Metropolis)
  - **Facilities** (School, Park, Factory, etc.)
  - **Plans** (linked to settlements with configurable selection policies)
- Multiple **selection policies**:
  - `Naive` — sequential facility selection  
  - `Balanced` — minimizes score differences  
  - `Economy` — prioritizes economic growth  
  - `Sustainability` — prioritizes environmental facilities
- Simulation step execution
- Actions log and error handling
- Full support for **backup** and **restore** functionality
- Clean memory handling (tested using `valgrind`)

---

## Technologies Used

| Component | Language | Build Tool |
|------------|-----------|------------|
| Core Simulation | C++ (C++11) | Makefile |
| Memory Analysis | Valgrind | CLI Tool |

---

## Directory Structure

```text
ReconstructionSimulation/
├── include/        # Header files (.h)
├── src/            # Implementation files (.cpp)
├── bin/            # Compiled executable output
├── makefile        # Build configuration
├── ExampleInput.txt  # Sample configuration file
└── README.md
