# Module 05: Polymorphism

Polymorphism (meaning **"many forms"**) is the ability of different classes to respond to the same interface or method call in their own unique way. C++ supports both **Compile-time** (Static) and **Run-time** (Dynamic) Polymorphism.

---

## 🎨 1. Compile-Time Polymorphism (Static Binding)

Decided by the compiler during compilation based on the arguments supplied. It has zero runtime performance overhead.

### A. Function Overloading
Multiple functions sharing the same name but having different parameter signatures (different type, number, or order of arguments).

### B. Operator Overloading
Giving custom meanings to standard C++ operators (like `+`, `-`, `*`, `<<`, `==`) when applied to user-defined objects.
```cpp
Complex operator+(const Complex& other) {
    return Complex(real + other.real, imag + other.imag);
}
```

---

## 🎭 2. Run-Time Polymorphism (Dynamic Binding)

Decided at runtime based on the actual type of object being pointed to. It requires using **pointers** or **references** to base classes.

### The `virtual` Keyword & `override`
By declaring a base class function as `virtual`, you tell the compiler to enable late binding. When a child class overrides it, the `override` keyword should be appended to verify that the base function actually exists (prevents typos!).

---

## ⚙️ 3. How Runtime Polymorphism Works: VTABLE and VPTR

Under the hood, C++ implements dynamic binding using two mechanisms:
1. **Virtual Table (VTABLE)**: A static table created by the compiler for each class containing virtual functions. It holds a list of function pointers pointing to the most specific virtual implementations for that class.
2. **Virtual Pointer (vptr)**: A hidden member pointer added by the compiler to every object of a class that contains virtual functions. It points to the class's VTABLE.

```
Object on Stack
[ vptr ] -------------> Class VTABLE
[ data ]                [ 0: &Derived::virtualFunc1 ]
                        [ 1: &Base::virtualFunc2    ]
```

When you call `basePtr->virtualFunc()`, C++ dereferences the `vptr` of the object, searches the class's `VTABLE`, and jumps directly to that memory address. This incurs a tiny runtime overhead.

---

## 🌫️ 4. Pure Virtual Functions and Abstract Classes

* **Pure Virtual Function**: A function declared in a base class that has no implementation (defined as `= 0`).
* **Abstract Class**: Any class containing at least one pure virtual function. You **cannot** instantiate objects of an abstract class. It serves purely as an **interface** contract.
* Any concrete child class **must** implement all pure virtual functions to be instantiable.

```cpp
class Shape { // Abstract class
public:
    virtual double area() const = 0; // Pure virtual function
};
```

---

## ⚠️ 5. Virtual Destructors: A Critical Safety Rule

> [!WARNING]
> **Always make your destructor `virtual` in any class that contains virtual functions!**
> If you delete a derived class object through a base class pointer and the base class destructor is NOT virtual, C++ performs **undefined behavior**—typically calling *only* the base destructor. The derived destructor is skipped, leading to major **memory leaks** of resources owned by the derived class!

```cpp
class Base {
public:
    virtual ~Base() { ... } // Crucial!
};
```

---

## 🔍 6. Runtime Type Information (RTTI)

C++ provides RTTI features to identify and cast types at runtime:
1. **`dynamic_cast<Type*>`**: Safely downcasts a base pointer to a derived pointer. If the cast is illegal (e.g. casting a `Circle` pointer to a `Rectangle`), it returns `nullptr`. (Requires the base class to have at least one virtual function).
2. **`typeid(object)`**: Returns reference to a `std::type_info` object representing the exact type of the object. Useful for debugging.

---

## 🔍 Code Walkthrough

Now open [main.cpp](./main.cpp) to see a comprehensive `Shape` hierarchy that demonstrates:
1. Compile-time operator overloading (`<<` for printing, `+` for merging shapes).
2. Run-time polymorphic dispatching of area calculations.
3. Proof of memory leaks when deleting without virtual destructors.
4. RTTI (`dynamic_cast`) safely identifying circles vs rectangles in a list of shapes.
