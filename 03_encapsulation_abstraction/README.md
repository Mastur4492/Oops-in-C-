# Module 03: Encapsulation and Abstraction

This module details two central pillars of Object-Oriented Programming: **Encapsulation** and **Abstraction**. We will look at how to protect object integrity and hide complex systems using getters, setters, const member functions, the `mutable` keyword, and friendship.

---

## 🔒 1. Encapsulation (Data Hiding)

**Encapsulation** is the bundling of data (attributes) and the methods (behaviors) that operate on that data into a single unit (a class), while restricting direct access to the object's components.

### Why Encapsulate?
If any external code could change an object's internal variables directly, it could easily put the object in an **invalid state** (e.g., setting a bank account balance to a negative number or a person's age to -5).
By making data members `private` and exposing public getter/setter methods, we control modifications and enforce rules:

```cpp
class BankAccount {
private:
    double balance; // Private data: cannot be mutated directly!
public:
    void deposit(double amount) {
        if (amount > 0) { // Enforcing business logic rules!
            balance += amount;
        }
    }
};
```

---

## 🌫️ 2. Abstraction

**Abstraction** is the act of hiding complex implementation details from the user and exposing only essential features.
* **The Car Analogy 🚗**: When you drive a car, you use the accelerator pedal, steering wheel, and brakes (the abstract interface). You do not need to know the physics of combustion, thermodynamics, or gear ratios (the implementation details) to drive.
* In C++, abstraction is achieved using:
  * Headers (`.h` containing interfaces) and Source (`.cpp` containing details).
  * Abstract classes with pure virtual functions (which we will study in Module 5).

---

## ❄️ 3. Const Member Functions & the Mutable Keyword

### Const Member Functions
If you declare an object as `const`, you promise that its state will not change. A const object can **only** call member functions that are explicitly marked with the `const` keyword.
* A `const` member function guarantees that it will not modify any of the class's data members.

```cpp
class Circle {
    double radius;
public:
    double getRadius() const { // Promises not to change radius!
        return radius;
    }
};
```

### The `mutable` Keyword
Sometimes, you have a `const` member function but you *need* to modify a specific data member that doesn't change the logical state of the object (e.g., debug counters, mutex locks, or database caches).
* Declaring a variable as `mutable` allows it to be modified even inside a `const` member function!

---

## 🤝 4. Friend Functions and Friend Classes

Normally, private members are inaccessible from outside the class. However, C++ provides the `friend` keyword to override this rule in controlled situations.

1. **Friend Function**: An external function declared as a friend inside the class. It can access all private and protected members of that class.
2. **Friend Class**: An entire class declared as a friend. All member functions of the friend class can access the private/protected members of the host class.

> **Warning ⚠️**: Friendship should be used sparingly! Giving too many classes friend privileges violates the core principle of encapsulation. It is typically reserved for closely-related utility classes or overloaded operators.

---

## 🔍 Code Walkthrough

Now open [main.cpp](./main.cpp) to see a comprehensive `BankAccount` simulation that enforces transaction limits (encapsulation), uses a `mutable` audit log counter inside const methods, and permits a specialized `BankAuditor` class (friend class) to audit balances directly.
