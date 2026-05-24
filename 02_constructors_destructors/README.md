# Module 02: Constructors and Destructors

This module covers the complete lifecycle of a C++ object—from creation (using various constructors) to deletion (using destructors). We will also learn how to manage dynamic resources safely using Copy and Move semantics.

---

## 🏗️ What is a Constructor?

A **Constructor** is a special member function that is automatically called when an object of a class is created.
* It has the **same name as the class**.
* It has **no return type** (not even `void`).
* It is primarily used to initialize the object's data members.

### Types of Constructors
1. **Default Constructor**: Takes no arguments. If you don't define any constructor, C++ automatically creates an empty default constructor for you.
2. **Parameterized Constructor**: Takes arguments to initialize members with custom values.
3. **Copy Constructor**: Initializes a new object as a copy of an existing object of the same class.
4. **Move Constructor (C++11)**: Transfers ownership of dynamic resources from a temporary (rvalue) object instead of copying them (extremely fast).

---

## ⚡ Member Initialization Lists

In C++, you should prefer **Member Initialization Lists** over assignment inside the constructor body:

```cpp
// ❌ Poor Style (Assignment inside body)
class Vector {
    double x, y;
public:
    Vector(double a, double b) {
        x = a; // first default-initialized, then assigned
        y = b;
    }
};

//  Best Practice (Member Initialization List)
class Vector {
    double x, y;
public:
    Vector(double a, double b) : x(a), y(b) {} // direct initialization!
};
```
* **Why?** It is more efficient because it avoids double-initialization (once during member creation, once inside the body). It is also **mandatory** for initializing `const` members and references.

---

## 📋 Shallow Copy vs. Deep Copy

When copying objects that contain pointers to heap-allocated memory, understanding copies is vital:

### 1. Shallow Copy (Default)
Copies the values of the variables as-is. If the class holds a pointer, the copy constructor will copy the address of the pointer.
* **Problem**: Both objects now point to the **same** heap memory address. If one object is destroyed, it deletes the heap memory, leaving the other object with a dangling pointer (crash or memory corruption when the second destructor runs!).

### 2. Deep Copy
Allocates fresh memory on the heap for the new object and copies the actual values from the source object.
* **Solution**: Each object has its own unique, independent copy of the dynamic memory.

---

## 🚀 C++11 Move Semantics (Move Constructor)

In standard C++, when a temporary object (an rvalue) is copied, a deep copy is performed, allocating and deallocating memory, only for the temporary to immediately die. C++11 introduced **Move Semantics** to solve this.

* **Move Constructor**: Instead of copying, we **steal** the resources from the temporary object and point its pointers to `nullptr`.
* It uses an **rvalue reference** (`Type&&`) and `std::move()` to cast an object to an rvalue, allowing resources to be moved.

---

## 🧹 Destructors

A **Destructor** is a special member function that is automatically called when an object goes out of scope or is explicitly deleted.
* It has the **same name as the class**, prefixed with a tilde (`~`).
* It has **no arguments** and **no return type**.
* Used to clean up resources, close files, release database connections, and **deallocate heap memory** (`delete`/`delete[]`).

---

## 🔍 Code Walkthrough

Open [main.cpp](./main.cpp) to see a custom `DynamicArray` class that dynamically allocates heap memory to demonstrate:
1. Default, Parameterized, and Delegating constructors.
2. The catastrophic failure of a Shallow Copy vs the safety of a Deep Copy.
3. The high-performance boost of Move Constructors and Move Assignments.
4. Clean destruction patterns.
