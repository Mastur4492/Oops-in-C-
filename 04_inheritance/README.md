# Module 04: Inheritance

This module explores **Inheritance**, which allows a class (Derived/Child) to acquire the attributes and methods of an existing class (Base/Parent), promoting code reusability and establishing hierarchical relationships.

---

## 🌲 1. Base Class vs. Derived Class

* **Base Class (Parent)**: The existing class being inherited from.
* **Derived Class (Child)**: The new class that inherits features and can add its own new variables and functions.

Syntax:
```cpp
class Child : public Parent {
    // Child class members
};
```

---

## 🔒 2. Modes of Inheritance

When inheriting, you can specify how the base class members are visible inside the derived class. This is called the **mode of inheritance**:

| Base Class Access Level | `: public Base` | `: protected Base` | `: private Base` |
| :--- | :--- | :--- | :--- |
| **`public`** members | Remains `public` | Becomes `protected` | Becomes `private` |
| **`protected`** members | Remains `protected` | Remains `protected` | Becomes `private` |
| **`private`** members | Inaccessible | Inaccessible | Inaccessible |

* **Public Inheritance (`: public`)**: The most common. Model an **"IS-A"** relationship (e.g., a `Dog` **is a** `Animal`).
* **Protected Inheritance (`: protected`)**: Used for restricted structural relations.
* **Private Inheritance (`: private`)**: Models **"implemented in terms of"** (e.g., building a `Stack` class by privately inheriting from a `List` class).

---

## 🔄 3. Constructor and Destructor Order

When an object of a derived class is created or destroyed:
1. **Construction Order**: Parent constructor runs **first**, then child constructor.
2. **Destruction Order**: Child destructor runs **first**, then parent destructor (reverse order).

* *Why?* The child class might depend on parent members, so the parent must exist first. Conversely, child members must be cleaned up before parent structures dismantle.

---

## 💎 4. The Diamond Problem & Virtual Base Classes

The **Diamond Problem** occurs in C++ due to support for **Multiple Inheritance** (inheriting from more than one class).

### The Scenario:
```
      [ Device ]
      /        \
 [ Computer ] [ Console ]
      \        /
     [ GamingRig ]
```
If class `Device` has a variable `id`, and both `Computer` and `Console` inherit from `Device`, then `GamingRig` (inheriting from both `Computer` and `Console`) will receive **two separate copies** of `Device`.
* **Problem**: Ambiguity! The compiler does not know whether `rig.id` refers to the `Computer` copy or the `Console` copy.

### The Solution: Virtual Base Class
By using the `virtual` keyword during inheritance, C++ ensures that only **one single shared instance** of the base class is created in the hybrid derived class:

```cpp
class Computer : virtual public Device { ... };
class Console : virtual public Device { ... };
class GamingRig : public Computer, public Console { ... }; // Resolves ambiguity!
```

---

## 🔍 Code Walkthrough

Now open [main.cpp](./main.cpp) to see a fully realized game console setup:
1. Base class `Device` showing constructor logs.
2. Single and Multilevel inheritance chains.
3. Multiple inheritance creating a `GamingRig`.
4. A Virtual Base Class implementation resolving the Diamond Problem.
