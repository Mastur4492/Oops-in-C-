/**
 * Module 05: Static and Dynamic Polymorphism.
 * 
 * Demonstrates:
 * 1. Compile-Time (Static) Polymorphism: Function & Operator Overloading (ComplexNumber).
 * 2. Abstract Classes (Interfaces) and Pure Virtual Functions (Shape).
 * 3. Run-time (Dynamic) Polymorphism using base pointers.
 * 4. RTTI: dynamic_cast & typeid.
 * 5. The Critical Importance of Virtual Destructors to avoid memory leaks.
 */

#include <iostream>
#include <vector>
#include <string>
#include <typeinfo> // Required for typeid

// ===================================================
// 1. Compile-Time Polymorphism (Static Binding)
// ===================================================
class ComplexNumber {
private:
    double real;
    double imag;

public:
    ComplexNumber(double r = 0, double i = 0) : real(r), imag(i) {}

    // Function Overloading (Static Binding)
    void add(double scalar) {
        real += scalar;
    }
    
    void add(const ComplexNumber& other) {
        real += other.real;
        imag += other.imag;
    }

    // Operator Overloading (Overloading '+' binary operator)
    ComplexNumber operator+(const ComplexNumber& other) const {
        return ComplexNumber(real + other.real, imag + other.imag);
    }

    // Operator Overloading (Overloading '<<' stream insertion as a non-member friend function)
    friend std::ostream& operator<<(std::ostream& out, const ComplexNumber& c) {
        out << c.real << " + " << c.imag << "i";
        return out;
    }
};


// ===================================================
// 2. Run-Time Polymorphism (Dynamic Binding)
// ===================================================

// Abstract Base Class (acting as an Interface)
class Shape {
public:
    // Pure Virtual Functions (making this class abstract and instantiable only via child classes)
    virtual double area() const = 0;
    virtual void draw() const = 0;

    // CRITICAL: Virtual Destructor! Enables derived destructors to fire when deleted through a Shape* pointer.
    virtual ~Shape() {
        std::cout << "[Shape Destructor] Abstract Shape base cleaned up." << std::endl;
    }
};

// Concrete derived class: Circle
class Circle : public Shape {
private:
    double radius;
    int* dynamicCircleID; // Simulated heap resource to test destructors!

public:
    Circle(double r, int id) : radius(r) {
        dynamicCircleID = new int(id);
        std::cout << "[Circle Constructor] Circle created with radius " << radius << "." << std::endl;
    }

    // Overriding the base pure virtual methods
    double area() const override {
        return 3.14159 * radius * radius;
    }

    void draw() const override {
        std::cout << "Drawing a Circle 🔴 (ID: " << *dynamicCircleID << ") with area " << area() << std::endl;
    }

    // Circle-specific method (not in base class)
    void roll() const {
        std::cout << "The circle is rolling away!" << std::endl;
    }

    ~Circle() override {
        std::cout << "[Circle Destructor] Deallocating Circle dynamic ID tag..." << std::endl;
        delete dynamicCircleID; // Freeing dynamic resource
    }
};

// Concrete derived class: Rectangle
class Rectangle : public Shape {
private:
    double width, height;

public:
    Rectangle(double w, double h) : width(w), height(h) {
        std::cout << "[Rectangle Constructor] Rectangle created." << std::endl;
    }

    double area() const override {
        return width * height;
    }

    void draw() const override {
        std::cout << "Drawing a Rectangle 🟦 with area " << area() << std::endl;
    }

    ~Rectangle() override {
        std::cout << "[Rectangle Destructor] Rectangle cleaned up." << std::endl;
    }
};


// ===================================================
// 3. Virtual Destructor Danger Demonstration Classes
// ===================================================

class BadBase {
public:
    BadBase() {}
    
    // NON-VIRTUAL DESTRUCTOR! (Danger Zone!)
    ~BadBase() {
        std::cout << "[BadBase Destructor] Base cleanup completed." << std::endl;
    }
};

class BadDerived : public BadBase {
private:
    int* leakedResource;

public:
    BadDerived() {
        leakedResource = new int[100]; // Allocates dynamic array
        std::cout << "[BadDerived Constructor] Allocated resource array." << std::endl;
    }

    ~BadDerived() {
        std::cout << "[BadDerived Destructor] Cleaning up resource array!" << std::endl;
        delete[] leakedResource;
    }
};


int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Module 05: Polymorphism              " << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // --- 1. Compile-Time Polymorphism ---
    std::cout << "--- 1. Compile-Time Polymorphism (Static Binding) ---" << std::endl;
    ComplexNumber c1(3.0, 4.0);
    ComplexNumber c2(1.5, 2.5);

    std::cout << "c1 = " << c1 << std::endl;
    std::cout << "c2 = " << c2 << std::endl;

    // Test function overloading
    c1.add(5.0); // add(double) called
    std::cout << "After adding scalar 5.0 to c1: " << c1 << std::endl;

    c1.add(c2);  // add(ComplexNumber) called
    std::cout << "After adding c2 to c1: " << c1 << std::endl;

    // Test operator overloading '+'
    ComplexNumber c3 = c1 + c2;
    std::cout << "c3 (c1 + c2) = " << c3 << std::endl << std::endl;


    // --- 2. Run-Time Polymorphism ---
    std::cout << "--- 2. Run-Time Polymorphism (Dynamic Binding) ---" << std::endl;
    // We create a vector of Base pointers pointing to Derived objects
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle(5.0, 999));
    shapes.push_back(new Rectangle(4.0, 6.0));
    shapes.push_back(new Circle(3.0, 777));

    std::cout << "\nExecuting polymorphic drawing:" << std::endl;
    for (const Shape* shape : shapes) {
        shape->draw(); // Late binding: calls appropriate draw() depending on true object type!
    }
    std::cout << std::endl;


    // --- 3. Runtime Type Information (RTTI) ---
    std::cout << "--- 3. Runtime Type Information (dynamic_cast / typeid) ---" << std::endl;
    for (const Shape* shape : shapes) {
        // typeid prints the real class type
        std::cout << "Real Object Class Type: " << typeid(*shape).name() << std::endl;

        // dynamic_cast is used to safely downcast base pointer back to derived circle pointer.
        // It returns nullptr if the object is NOT actually a Circle!
        const Circle* circlePtr = dynamic_cast<const Circle*>(shape);
        if (circlePtr != nullptr) {
            std::cout << " -> Match! Circle detected. Invoking circle-specific roll(): ";
            circlePtr->roll();
        } else {
            std::cout << " -> No Match! This shape is not a circle." << std::endl;
        }
    }
    std::cout << std::endl;


    // --- 4. The Critical Value of Virtual Destructors ---
    std::cout << "--- 4. Destructor Leak Hazard Demonstration ---" << std::endl;
    {
        std::cout << "A. Creating dynamic object with NO VIRTUAL DESTRUCTOR in base:" << std::endl;
        BadBase* leakObj = new BadDerived(); // Upcast!
        
        std::cout << "\nDeleting pointer through BadBase*:" << std::endl;
        delete leakObj; 
        // Notice: BadDerived's destructor IS NOT CALLED! Only BadBase's destructor runs.
        // This causes a memory leak of the leakedResource!
    }
    std::cout << std::endl;

    {
        std::cout << "B. Creating dynamic object WITH VIRTUAL DESTRUCTOR in base (Correct):" << std::endl;
        Shape* safeObj = new Circle(4.0, 888); // Upcast!
        
        std::cout << "\nDeleting pointer through Shape*:" << std::endl;
        delete safeObj;
        // Notice: Circle's destructor runs first, then Shape's! Clean deallocation, no memory leaks.
    }
    std::cout << std::endl;

    // Cleanup rest of the shapes vector (polymorphically clean because of virtual destructor)
    std::cout << "Cleaning up shapes vector..." << std::endl;
    for (Shape* shape : shapes) {
        delete shape;
    }

    std::cout << "\nProgram successfully completed!" << std::endl;
    return 0;
}
