# Module 06: Advanced OOP Concepts

This final module covers advanced, modern, and production-level C++ OOP techniques: static members, method chaining, implicit conversion prevention, nested structures, generic programming (templates), the RAII pattern, and C++ Smart Pointers.

---

## ⚡ 1. Static Members

* **Static Data Members**: Variables shared by **all** instances of a class. It exists at the class level and resides in global memory, not within individual objects.
* **Static Member Functions**: Utility functions that operate at the class level rather than on an object. They **cannot** access non-static variables or call non-static methods, as they do not receive a `this` pointer.

```cpp
class Counter {
public:
    static int count; // Declaration
    static void increment() { count++; }
};
int Counter::count = 0; // Definition outside class!
```

---

## 🔗 2. The `this` Pointer & Method Chaining

Every object has access to its own address through an implicit pointer called the **`this` pointer**.
* You can return a reference to the current object (`return *this;`) from member functions. This allows you to **chain methods** together in a single statement:

```cpp
class Player {
public:
    Player& setName(string name) { this->name = name; return *this; }
    Player& setScore(int score) { this->score = score; return *this; }
};
// Method Chaining!
Player p;
p.setName("Hero").setScore(100);
```

---

## 🛑 3. Preventing Implicit Conversions: The `explicit` Keyword

In C++, any constructor taking a **single argument** acts as an implicit conversion operator. The compiler will automatically cast that single argument type to your class type behind the scenes.
* **The Hazard**: This can lead to silent, hard-to-detect bugs.
* **The Cure**: Mark the constructor as **`explicit`** to disable implicit conversions, forcing users to explicitly write the cast.

```cpp
class Folder {
public:
    explicit Folder(int capacity) { ... } // Prevents implicit casting!
};
```

---

## 🏛️ 4. Nested (Inner) Classes

C++ allows you to define a class inside another class.
* Useful for hiding helper helper structures or models (like a `Node` inside a `LinkedList` class) that are only useful within the parent scope.

---

## 🧹 5. RAII (Resource Acquisition Is Initialization)

**RAII** is the core resource management pattern of C++.
* **Core Rule**: Hold a resource (heap memory, database connections, files, locks) in an object, acquire it in the constructor, and **automatically release it** in the destructor.
* When the object goes out of scope (normal exit, return, or exception), the destructor runs automatically, guaranteeing no resource leaks.

---

## 🧠 6. C++ Smart Pointers (C++11/C++14)

Raw pointers (`Type*`) require manually matching `new` and `delete`. This is highly error-prone. Modern C++ solves this using **Smart Pointers** (found in `<memory>`), which implement RAII and manage lifetimes automatically:

1. **`std::unique_ptr<T>`**:
   * Exclusive ownership. Only *one* pointer can own the resource.
   * Cannot be copied, but can be **moved** using `std::move()`.
   * Automatically deletes memory when it goes out of scope.
2. **`std::shared_ptr<T>`**:
   * Shared ownership. Multiple pointers can point to the same resource.
   * Tracks a **reference count**. When the last `shared_ptr` is destroyed, the reference count drops to 0, and the heap resource is automatically deleted.
3. **`std::weak_ptr<T>`**:
   * Non-owning observer of a resource managed by `shared_ptr`.
   * Does not increment the reference count.
   * Prevents **circular reference loops** (where two shared pointers reference each other and are leaked forever).

---

## 🧩 7. OOP + Templates (Generic Programming)

Templates let you write classes that work with *any* data type while maintaining full OOP features.

```cpp
template <typename T>
class Storage {
private:
    T item;
public:
    void save(T val) { item = val; }
};
```

---

## 🔍 Code Walkthrough

Now open [main.cpp](./main.cpp) to see a custom `DatabaseConnectionManager` class that combines all of these:
1. Static active connection counters.
2. Chained connection configuration.
3. Explicit construction preventing unintended configurations.
4. Smart pointer management.
5. Generic Database Table simulation using templates.
