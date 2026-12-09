# Student Project Management System

**English** | [Русский](README.ru.md)

A desktop application for managing student projects, teams, tasks and project results. Developed as a course project in object-oriented programming at Novosibirsk State University.

The application has a Russian-language graphical interface and stores its data in a local SQLite database.

## Features

- Add, edit, remove and search for students and projects.
- Create teams, manage their members and assign team leaders.
- Create individual and team tasks with deadlines, statuses and assignees.
- Track project progress and record project results.
- Save changes automatically and restore data when the application starts.

## Technology stack

| Technology | Purpose |
| --- | --- |
| C++17 and STL | Application logic and object-oriented model |
| Qt Widgets | Desktop graphical interface |
| Qt SQL and SQLite | Local data storage |
| CMake | Build configuration |
| Google Test | Unit and database integration tests |
| Microsoft Code Coverage and ReportGenerator | Line coverage report |
| Doxygen and Graphviz | Technical documentation and class diagrams |

## Architecture

```mermaid
classDiagram
    MainWindow --> System : operations
    MainWindow --> DB : persistence
    DB ..> System : save and load
    System *-- Student
    System *-- Project
    System *-- Team
    System *-- Task
    Task <|-- IndividualTask
    Task <|-- TeamTask
```

| Class | Responsibility |
| --- | --- |
| `Student` | Student ID, name and academic group |
| `Project` | Project information, deadline, status and result |
| `Team` | Project membership, team members and leader |
| `Task` | Abstract base class for project tasks |
| `IndividualTask` | Task with at most one assignee |
| `TeamTask` | Task with multiple possible assignees |
| `System` | Coordinates operations and maintains relationships between objects |
| `DB` | Creates the SQLite schema and saves or loads system data |
| `MainWindow` | Displays data and handles user actions |

### OOP principles

- **Encapsulation:** class fields are private and accessed through methods. Team membership and status validation are handled by the relevant classes.
- **Inheritance:** `IndividualTask` and `TeamTask` inherit shared fields and methods from `Task`.
- **Polymorphism:** `System` stores both task types in `std::vector<std::unique_ptr<Task>>` and uses virtual methods to manage assignees. A virtual destructor allows safe deletion through base class pointers.
- **Separation of responsibilities:** the GUI, domain logic and database are implemented separately.

### Data storage and progress

The database contains six tables: `students`, `projects`, `teams`, `team_students`, `tasks` and `task_students`. Relationships are stored using IDs and foreign keys. Saving uses a transaction; loading builds a temporary `System` before replacing the current data on success.

Project progress is calculated as the number of completed tasks divided by the total number of tasks, multiplied by 100. A project with no tasks has 0% progress. Project status is set separately from calculated progress.

## Project structure

```text
.
├── src/                 # Application classes (.h and .cpp)
├── tests/               # Google Test sources
├── coverage/html/       # HTML coverage report
├── docs/html/           # Generated Doxygen documentation
├── docs/screenshots/    # Five application tabs with demonstration data
├── main.cpp             # Application entry point
├── CMakeLists.txt       # Build configuration
├── Doxyfile             # Doxygen configuration
├── README.md            # English README
└── README.ru.md         # Russian README
```

## Build and run

The instructions below are for Windows with MSVC. The application was tested with Qt 6.8.3 (MSVC x64).

Requirements:

- A C++17-compatible MSVC toolchain and Windows SDK
- CMake and Git
- Qt 6 with Core, Widgets and SQL (including the QSQLITE driver)

Open an x64 Developer PowerShell for Visual Studio and clone the repository:

```powershell
git clone https://github.com/kzemlyanko-wq/25946_ZemlyankoKN_oop_project.git
cd 25946_ZemlyankoKN_oop_project
```

Adjust the Qt installation path if necessary. Use the MSVC Qt package that matches your compiler and architecture.

```powershell
$qt = "C:\Qt\6.8.3\msvc2022_64"
$env:Path = "$qt\bin;$env:Path"
cmake -S . -B build -DCMAKE_PREFIX_PATH="$qt"
cmake --build build --config Release
```

For the Visual Studio multi-configuration generator, run:

```powershell
.\build\Release\student_projects.exe
```

The database is created automatically in the local application data directory (`StudentProjects/projects.db`). To open a separate demo database:

```powershell
.\build\Release\student_projects.exe --database demo.db --demo
```

`--database` selects the database file. `--demo` adds sample data only if the database is empty. The database directory must exist and be writable.

## Testing

Google Test is fetched by CMake when tests are enabled, so the first test configuration needs internet access to GitHub. From the same developer shell with Qt on `PATH`:

```powershell
cmake -S . -B build-tests -DCMAKE_PREFIX_PATH="$qt" -DBUILD_TESTING=ON -DBUILD_DB_TESTS=ON
cmake --build build-tests --config Debug
ctest --test-dir build-tests -C Debug --output-on-failure
```

To run only the domain unit tests without Qt, configure a separate build directory:

```powershell
cmake -S . -B build-unit -DBUILD_APP=OFF -DBUILD_TESTING=ON -DBUILD_DB_TESTS=OFF
cmake --build build-unit --config Debug
ctest --test-dir build-unit -C Debug --output-on-failure
```

| Test suite | Tests |
| --- | ---: |
| Student | 3 |
| Team | 3 |
| Project | 3 |
| Task | 5 |
| System | 16 |
| DB | 13 |
| **Total passed in the last recorded run** | **43/43** |

CTest lists 31 entries for the full suite: 30 unit tests plus one database integration test executable containing 13 Google Test cases. Integration tests use temporary SQLite databases.

## Code coverage

The recorded line coverage is **90.01% (703/781 lines)** for six implementation files. GUI code, `main.cpp`, test sources and third-party code are excluded from this measurement.

| File | Covered lines | Line coverage |
| --- | ---: | ---: |
| Student.cpp | 20/20 | 100% |
| Team.cpp | 41/41 | 100% |
| Project.cpp | 43/43 | 100% |
| Task.cpp | 90/90 | 100% |
| System.cpp | 279/287 | 97.21% |
| DB.cpp | 230/300 | 76.67% |
| **Total** | **703/781** | **90.01%** |

[Coverage report](coverage/html/index.html)

The line coverage report was regenerated after the comment-only updates. Its source listings match the documented version.

## Documentation

[Doxygen documentation](docs/html/index.html) contains English API pages for all nine application classes, source listings, search and class diagrams.

[Task inheritance diagram](docs/html/class_task__inherit__graph.svg) · [MainWindow dependency diagram](docs/html/class_main_window__coll__graph.svg)

To regenerate the documentation with Doxygen and Graphviz available on `PATH`:

```powershell
doxygen Doxyfile
```

The documentation was generated using Doxygen 1.14.0 and Graphviz 16.0.0. Open `docs/html/index.html` or `coverage/html/index.html` in a browser after cloning the repository. GitHub's file viewer does not serve these HTML reports as websites.

## Interface

The application contains five tabs: Students, Projects, Teams, Tasks and Results. Each tab provides a searchable table. The Results tab displays completed task counts, calculated progress and the recorded project result.

Screenshots use fictional demonstration records.

### Students

![Students](docs/screenshots/students.png)

### Projects

![Projects](docs/screenshots/projects.png)

### Teams

![Teams](docs/screenshots/teams.png)

### Tasks

![Tasks](docs/screenshots/tasks.png)

### Results

![Results](docs/screenshots/results.png)

## Author

Kirill Zemlyanko — Novosibirsk State University, group 25946.
