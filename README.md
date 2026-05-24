# 🚀 Mastering Object-Oriented Programming (OOP) in C++

Welcome to the ultimate C++ Object-Oriented Programming learning repository! This workspace is designed as a hands-on, step-by-step curriculum to help you master OOP principles—from basic concepts of classes and objects to high-performance move semantics, abstract interfaces, and advanced memory management with Smart Pointers.

Each directory is a self-contained module containing a pedagogical **`README.md`** explaining the concepts and a fully-working, heavily-commented **`main.cpp`** file that demonstrates the principles in action.

---

## 🗺️ Learning Roadmap

```mermaid
graph TD
    A["01. Classes & Objects"] --> B["02. Constructors & Destructors"]
    B --> C["03. Encapsulation & Abstraction"]
    C --> D["04. Inheritance (Hierarchy)"]
    D --> E["05. Polymorphism (Dynamic & Static)"]
    E --> F["06. Advanced OOP (RAII, Templates, Smart Pointers)"]
    
    style A fill:#4F46E5,stroke:#312E81,stroke-width:2px,color:#fff
    style B fill:#0EA5E9,stroke:#0369A1,stroke-width:2px,color:#fff
    style C fill:#10B981,stroke:#047857,stroke-width:2px,color:#fff
    style D fill:#F59E0B,stroke:#B45309,stroke-width:2px,color:#fff
    style E fill:#EC4899,stroke:#BE185D,stroke-width:2px,color:#fff
    style F fill:#8B5CF6,stroke:#6D28D9,stroke-width:2px,color:#fff
```

---

## 📂 Curriculum Index

| Module | Description | Key Concepts Explored | Link |
| :--- | :--- | :--- | :--- |
| **01** | **Classes & Objects** | Structs vs Classes, attributes, methods, access specifiers (`public`/`private`/`protected`), Heap/Stack objects. | [01_classes_and_objects](./01_classes_and_objects) |
| **02** | **Constructors & Destructors** | Lifecycles, initialization lists, Shallow vs Deep Copy, Delegating, and C++11 Move Semantics (`std::move`). | [02_constructors_destructors](./02_constructors_destructors) |
| **03** | **Encapsulation & Abstraction** | Data hiding, getters/setters, `const` methods, `mutable` members, friend functions and friend classes. | [03_encapsulation_abstraction](./03_encapsulation_abstraction) |
| **04** | **Inheritance** | Single, multilevel, multiple, hierarchical, hybrid hierarchies, inheritance visibility modes, and Virtual Base Classes. | [04_inheritance](./04_inheritance) |
| **05** | **Polymorphism** | Overloading (Static), Overriding (Dynamic), `virtual`/`override`, VTABLE/vptr, abstract classes (interfaces), and RTTI. | [05_polymorphism](./05_polymorphism) |
| **06** | **Advanced OOP** | Statics, method chaining (`this`), explicit conversion prevention, templates in OOP, RAII, and Smart Pointers. | [06_advanced_oop](./06_advanced_oop) |

---

## 🛠️ How to Compile and Run (Windows)

All code files are designed using modern C++ standards (C++17/C++20). You can compile and run them using any modern C++ compiler (like `g++` from MinGW-w64 or Microsoft Visual C++ `cl`).

### Compiling with `g++` (Recommended)

1. Open PowerShell or Command Prompt.
2. Navigate to the module folder you want to run:
   ```powershell
   cd "c:\Users\mo.mastur\OneDrive\Desktop\oops\01_classes_and_objects"
   ```
3. Compile using C++17 or higher standard:
   ```powershell
   g++ -std=c++17 -Wall main.cpp -o app.exe
   ```
4. Run the executable:
   ```powershell
   .\app.exe
   ```

---

## 🏛️ The Four Pillars of OOP Quick Sheet

### 1. Encapsulation 🔒
* **What**: Bundling data (variables) and methods (functions) inside a class, while restricting direct access to components to prevent unauthorized modifications.
* **C++ Implementation**: Access specifiers (`private`/`protected` members) with public getters and setters.

### 2. Abstraction 🌫️
* **What**: Hiding complex implementation details and showing only the essential feature interface to the outside world.
* **C++ Implementation**: Header files (`.h` interface vs `.cpp` implementation) and Abstract Classes with pure virtual functions.

### 3. Inheritance 🌲
* **What**: Reusing and extending existing code by allowing a new class (derived) to inherit attributes and methods from an existing class (base).
* **C++ Implementation**: `: public BaseClass` derivation.

### 4. Polymorphism 🎭
* **What**: Meaning "many forms", it allows a single interface to represent different underlying forms (e.g., executing different behaviors depending on the exact object type).
* **C++ Implementation**: Function/operator overloading (compile-time) and virtual methods with pointers/references (runtime).

---

Happy coding and enjoy your C++ Object-Oriented Programming journey! 💻🔥
