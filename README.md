# 🎓 University Management System

A console-based **University Management System** built in modern **C++17**, designed as a comprehensive demonstration of core and advanced **Object-Oriented Programming (OOP)** principles. The system models real-world academic entities — students, faculty, staff, departments, and courses — using a clean, layered class hierarchy.

---

## 📖 Overview

This project simulates the core operations of a university's administrative backend: managing people (students, graduate students, teaching assistants, faculty, and staff), academic departments, and course offerings. It is built entirely with standard C++ (no external dependencies) and compiles to a single native executable.

The codebase is intentionally structured to showcase a wide range of OOP concepts in a cohesive, realistic domain model rather than isolated toy examples.

---

## ✨ Features

- Manage **Students**, **Graduate Students**, and **Teaching Assistants** with academic records, GPA, and enrolled courses
- Manage **Faculty** members with departments, designations, salaries, and teaching assignments
- Manage **Staff** with job titles, departments, and attendance logging
- Create and manage **Departments**, including faculty rosters and course offerings
- Create and manage **Courses**, including enrollment capacity, scheduling, and seat availability
- Generate **GPA and salary statistics** using reusable generic templates
- **File persistence** — save and load university data
- Rich **operator overloading** for natural comparisons and merging of entities (e.g. `department1 + department2`, `student1 > student2`)

---

## 🧠 OOP Concepts Demonstrated

| Concept | Where It's Used |
|---|---|
| **Encapsulation** | Private/protected data members with public getters/setters across all classes |
| **Single Inheritance** | `Student`, `Faculty`, `Staff` inherit from `Person` |
| **Multilevel Inheritance** | `GraduateStudent` inherits from `Student`, which inherits from `Person` |
| **Multiple Inheritance** | `TeachingAssistant` combines `Student` and `Faculty` characteristics |
| **Abstract Classes / Interfaces** | `Payable` and `Reportable` pure-virtual interfaces implemented by `Department` |
| **Polymorphism (Runtime)** | Virtual functions such as `displayInfo()` and `getRole()` overridden across the `Person` hierarchy |
| **Pure Virtual Functions** | `Person::getRole()`, `Payable::calculatePay()`, `Reportable::generateReport()` |
| **Constructors & Destructors** | Default, parameterized, and copy constructors with virtual destructors throughout |
| **Operator Overloading** | `==`, `<`, `>`, `+`, `+=`, `<<` for comparing, merging, and printing entities |
| **Function Overloading** | e.g. `Course::displayInfo()`, `Faculty::giveRaise()`, `Student::promote()` |
| **Static Members** | Class-wide counters (`totalPersons`, `totalCourses`, `totalDepartments`, etc.) |
| **Const Correctness** | Extensive use of `const` member functions and parameters |
| **Function Templates** | `findMax`, `findMin`, `computeAverage`, `printAll`, `sortAscending` |
| **Class Templates** | Generic `DataStore<T>` container with a full template specialization for `DataStore<double>` |
| **Composition** | `University` composes `Department`, `Course`, and pointers to `Person`-derived entities |
| **The `this` Pointer** | Used in inline functions such as `Person::greet()` |

---

## 🗂️ Project Structure

```
university-management-system/
├── include/                  # Header files (class declarations)
│   ├── Person.h
│   ├── Student.h
│   ├── GraduateStudent.h
│   ├── TeachingAssistant.h
│   ├── Faculty.h
│   ├── Staff.h
│   ├── Department.h
│   ├── Course.h
│   ├── University.h
│   └── Templates.h
├── src/                       # Implementation files (class definitions)
│   ├── Person.cpp
│   ├── Student.cpp
│   ├── GraduateStudent.cpp
│   ├── TeachingAssistant.cpp
│   ├── Faculty.cpp
│   ├── Staff.cpp
│   ├── Department.cpp
│   ├── Course.cpp
│   ├── University.cpp
│   └── main.cpp
├── Makefile                   # Build configuration (Linux/macOS)
├── run.bat                    # Build & run script (Windows)
└── README.md
```

> **Note:** Place all `.h` files inside `include/` and all `.cpp` files inside `src/` to match the paths expected by the `Makefile` and `run.bat`.

---

## 🏛️ Class Hierarchy

```
                        Person (abstract)
                       /    |    \
                Student  Faculty  Staff
                  |          
        ┌─────────┴─────────┐
   GraduateStudent   TeachingAssistant (also composes Faculty-like behavior)

        Payable (interface)         Reportable (interface)
                                          |
                                     Department

         University  ── composes ──►  Student*, Faculty*, Staff*,
                                       GraduateStudent*, TeachingAssistant*,
                                       Department, Course

         DataStore<T> ── generic container used for GPA / salary statistics
```

---

## ⚙️ Requirements

- A C++17-compatible compiler:
  - **g++** (MinGW on Windows, or GCC on Linux/macOS)
  - Alternatively, Clang or MSVC with C++17 support
- No third-party libraries required — the project only depends on the C++ Standard Library

---

## 🚀 Getting Started

### Clone the repository

```bash
git clone https://github.com/<your-username>/university-management-system.git
cd university-management-system
```

### Build & Run — Linux / macOS (using `make`)

```bash
make        # compiles the project
make run    # compiles (if needed) and runs the executable
make clean  # removes the compiled binary
```

### Build & Run — Windows (using `run.bat`)

```cmd
run.bat         :: compiles and runs university_system.exe
run.bat clean   :: removes the compiled executable
```

> Ensure `g++` (e.g. via [MinGW-w64](https://www.mingw-w64.org/)) is installed and added to your system `PATH` before running `run.bat`.

### Manual compilation (any platform)

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o university_system
./university_system
```

---

## 🧪 Sample Usage

Once running, the program presents a console-driven menu to:

1. Add/view students, graduate students, teaching assistants, faculty, and staff
2. Create departments and assign faculty to them
3. Create courses, enroll/drop students, and check seat availability
4. View GPA and salary statistics across the university
5. Save and reload university data from file

*(Exact menu flow is defined in `src/main.cpp`.)*

---

## 🛣️ Roadmap / Possible Extensions

- [ ] Persist data using a structured format (JSON/CSV) instead of a custom file format
- [ ] Add unit tests (e.g. with GoogleTest or Catch2)
- [ ] Add a simple GUI or web front end
- [ ] Introduce exception handling for invalid data entry
- [ ] Add role-based authentication for administrative actions

---

## 🤝 Contributing

Contributions are welcome! To contribute:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/your-feature`)
3. Commit your changes (`git commit -m "Add your feature"`)
4. Push to the branch (`git push origin feature/your-feature`)
5. Open a Pull Request

Please keep code style consistent with the existing codebase and document any new OOP concepts introduced.

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

---

## 👤 Author

Developed as an academic project to demonstrate applied Object-Oriented Programming design in C++.

Feel free to open an issue or discussion for questions, suggestions, or improvements.
