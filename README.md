# Student Project Management System

**English** | [Русский](README.ru.md)

This is my OOP course project at Novosibirsk State University. I made a desktop app to manage several student projects and see what is already done in each one.

You can add students, make teams and choose team leaders. Each task have a deadline, a status and people who work on it. You can search, edit and delete records. The app saves changes in SQLite, so the data stays there when you close it.

I wrote the project in C++17. I used Qt Widgets for the window and Qt SQL to work with the database. I use CMake to build the app and Google Test to run the tests.

## How it works

```mermaid
classDiagram
    MainWindow --> System : operations
    MainWindow --> DB : data storage
    DB ..> System : save and load
    System *-- Student
    System *-- Project
    System *-- Team
    System *-- Task
    Task <|-- IndividualTask
    Task <|-- TeamTask
```

`MainWindow` has the tabs and forms. For example, when you delete a project, the window calls a method in `System`. It removes the teams and tasks for that project. The students stay in the list. `DB` creates the SQLite tables and saves the data.

An individual task can have one person assigned to it. A team task can have several. Both task types inherit from `Task` and share fields like the name, deadline and status. `System` keeps them in one list of `std::unique_ptr<Task>`. Each task type has its own way to add a person through a virtual method.

`DB` uses a transaction when it saves. When it loads data, it first fills a temporary `System`. It replaces the current data only when loading succeeds. If there is an error, the app keeps the data it already has.

Project progress is the share of tasks that are done. For example, one task out of four gives 25%. A project with no tasks has 0% progress. You can change the project status separately.

## Project files

```text
.
├── src/                 # App classes (.h and .cpp)
├── tests/               # Google Test files
├── coverage/html/       # HTML coverage report
├── docs/html/           # Doxygen documentation
├── docs/screenshots/    # Screenshots of the five tabs
├── main.cpp             # Where the app starts
├── CMakeLists.txt       # Build settings
├── Doxyfile             # Doxygen settings
├── README.md            # English README
└── README.ru.md         # Russian README
```

## Build and run

I tested the project on Windows with MSVC x64 and Qt 6.8.3. To build it, you need these tools.

- MSVC with C++17 support and a Windows SDK
- CMake and Git
- Qt 6 Core, Widgets and SQL with the QSQLITE driver

Open x64 Developer PowerShell for Visual Studio and clone the project.

```powershell
git clone https://github.com/kzemlyanko-wq/25946_ZemlyankoKN_oop_project.git
cd 25946_ZemlyankoKN_oop_project
```

I use the Qt path shown below. If you have a different path, change `$qt`. Use the Qt build for MSVC x64.

```powershell
$qt = "C:\Qt\6.8.3\msvc2022_64"
$env:Path = "$qt\bin;$env:Path"
cmake -S . -B build -DCMAKE_PREFIX_PATH="$qt"
cmake --build build --config Release
```

If you used the Visual Studio generator, run the Release build like this.

```powershell
.\build\Release\student_projects.exe
```

On a normal start, the app creates `StudentProjects/projects.db` in its local app data folder. To try the app with sample data, run it with a separate database.

```powershell
.\build\Release\student_projects.exe --database demo.db --demo
```

Use `--database` to choose the database file. `--demo` adds sample data only if the database is empty. The folder for the file must already exist, and the app needs permission to write there.

## Tests

The first time you set up the tests, CMake downloads Google Test from GitHub. Run these commands in the same shell where you added Qt to `PATH`.

```powershell
cmake -S . -B build-tests -DCMAKE_PREFIX_PATH="$qt" -DBUILD_TESTING=ON -DBUILD_DB_TESTS=ON
cmake --build build-tests --config Debug
ctest --test-dir build-tests -C Debug --output-on-failure
```

You can also run only the unit tests without Qt.

```powershell
cmake -S . -B build-unit -DBUILD_APP=OFF -DBUILD_TESTING=ON -DBUILD_DB_TESTS=OFF
cmake --build build-unit --config Debug
ctest --test-dir build-unit -C Debug --output-on-failure
```

| Test group | Tests |
| --- | ---: |
| Student | 3 |
| Team | 3 |
| Project | 3 |
| Task | 5 |
| System | 16 |
| DB | 13 |
| **Passed in the last run** | **43/43** |

All 43 tests passed in the last run. CTest shows 31 entries because it runs the 13 database tests together in `student_projects_db_tests`. Those tests use temporary SQLite files.

## Code coverage

The tests covered **703 out of 781 lines (90.01%)** in six files with the app logic and database code. The number excludes the interface code, `main.cpp`, the tests and third-party libraries.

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

I updated the report after adding comments so the line numbers match the code.

## Documentation

In the [Doxygen documentation](docs/html/index.html), you can look at all nine classes, open the source code or search for a method. The pages are in English.

[Task inheritance diagram](docs/html/class_task__inherit__graph.svg) · [MainWindow dependency diagram](docs/html/class_main_window__coll__graph.svg)

If Doxygen and Graphviz are on `PATH`, you can build the documentation from the project folder.

```powershell
doxygen Doxyfile
```

I used Doxygen 1.14.0 and Graphviz 16.0.0. You can open both reports in a browser from your local copy of the project. The main files are `docs/html/index.html` and `coverage/html/index.html`.

## Screenshots

There is five tabs shown below with sample data. On the Results tab, you can see how many tasks are done and what each project has finished.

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
