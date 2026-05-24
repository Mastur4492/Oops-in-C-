# Module 01: Classes and Objects

In this module, you will learn the foundational concepts of Object-Oriented Programming (OOP) in C++: classes, objects, access modifiers, and memory allocation.

---

## 💡 What is a Class and an Object?

* **Class**: A user-defined data type that acts as a **blueprint** or template for creating objects. It defines what attributes (variables) and behaviors (functions) the objects will have, but it does *not* allocate memory itself.
* **Object**: An **instance** of a class. It is the actual entity that exists in memory and contains real data.

### The Blueprint Analogy 🏠
Think of a class as a house architectural blueprint. It defines the layout (rooms, doors) and utility hooks, but you cannot live in it. An object is the actual physical house built from that blueprint.

---

## ⚔️ Class vs Struct in C++

In C++, both `class` and `struct` can have member variables and member functions. The **only** technical difference is their default access level:
* **`class`**: Members are **`private`** by default.
* **`struct`**: Members are **`public`** by default.

> **Best Practice**: Use `struct` for simple plain-old data structures (PODs) without active behaviors, and use `class` when you need encapsulation, active methods, and private states.

---

## 🛡️ Access Specifiers

Access specifiers determine how members (variables and functions) of a class can be accessed from outside the class:

1. **`public`**: Accessible from anywhere outside the class.
2. **`private`**: Accessible *only* from within the member functions of the same class (or friend classes). This is the default.
3. **`protected`**: Accessible within the same class and its derived (child) classes.

---

## 🏛️ Defining Member Functions

You can define member functions in two ways:
1. **Inside the Class (Implicitly Inline)**:
   ```cpp
   class Student {
   public:
       void greet() {
           std::cout << "Hello!" << std::endl;
       }
   };
   ```
2. **Outside the Class (Using the Scope Resolution Operator `::`)**:
   Keep the class definition clean and declare only the prototype, then write the implementation elsewhere:
   ```cpp
   class Student {
   public:
       void greet(); // Declaration
   };

   void Student::greet() { // Implementation
       std::cout << "Hello!" << std::endl;
   }
   ```

---

## 💾 Creating Objects in Memory: Stack vs Heap

In C++, you can instantiate objects on the Stack or on the Heap:

### 1. Stack Allocation (Automatic Lifetime)
Objects are allocated in stack memory, which is fast. The object is automatically destroyed when it goes out of scope.
```cpp
Student s1; // Allocated on the stack
s1.name = "Alice";
```

### 2. Heap Allocation (Dynamic Lifetime)
Objects are allocated on the heap using the `new` keyword. You must manually release the memory using `delete` when you are done, otherwise it causes a **memory leak**.
```cpp
Student* sptr = new Student(); // Allocated on the heap
sptr->name = "Bob";            // Use the arrow operator (->) to access members
delete sptr;                   // Manually deallocate memory!
```

---

## 🔍 Code Walkthrough

Now open and compile [main.cpp](./main.cpp) to see all these concepts implemented with detailed comments and interactive console outputs.
