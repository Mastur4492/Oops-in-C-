/**
 * Module 04: Inheritance hierarchies and Diamond Problem resolution.
 * 
 * Demonstrates:
 * 1. Single and Multilevel Inheritance.
 * 2. Constructor & Destructor execution orders.
 * 3. Inheritance visibility levels (public, protected, private).
 * 4. The Diamond Problem in Multiple Inheritance.
 * 5. Resolution using Virtual Base Classes.
 */

#include <iostream>
#include <string>

// ==========================================
// 1. Basic Single & Multilevel Inheritance
// ==========================================

class Animal {
public:
    Animal() { std::cout << "[Animal Constructor] Animal created." << std::endl; }
    ~Animal() { std::cout << "[Animal Destructor] Animal destroyed." << std::endl; }
    
    void eat() { std::cout << "Animal is eating generic food." << std::endl; }
};

// Single Inheritance: Dog inherits publicly from Animal
class Dog : public Animal {
public:
    Dog() { std::cout << "[Dog Constructor] Dog created." << std::endl; }
    ~Dog() { std::cout << "[Dog Destructor] Dog destroyed." << std::endl; }
    
    void bark() { std::cout << "Woof! Woof!" << std::endl; }
};

// Multilevel Inheritance: GoldenRetriever inherits from Dog (which inherits from Animal)
class GoldenRetriever : public Dog {
public:
    GoldenRetriever() { std::cout << "[GoldenRetriever Constructor] Retriever created." << std::endl; }
    ~GoldenRetriever() { std::cout << "[GoldenRetriever Destructor] Retriever destroyed." << std::endl; }
    
    void playFetch() { std::cout << "Golden Retriever is happily retrieving the ball!" << std::endl; }
};


// ==========================================
// 2. The Diamond Problem & Virtual Inheritance
// ==========================================

// Base Class at top of diamond
class Device {
protected:
    std::string serialNumber;

public:
    Device(std::string sn) : serialNumber(sn) {
        std::cout << "[Device Constructor] Device SN: " << serialNumber << " created." << std::endl;
    }
    ~Device() {
        std::cout << "[Device Destructor] Device SN: " << serialNumber << " destroyed." << std::endl;
    }
};

// Left Branch: Computer inherits from Device
// We use 'virtual public' to ensure that if a further derived class inherits from Computer
// and another device, only ONE instance of the Device sub-object is created.
class Computer : virtual public Device {
protected:
    int ramGB;

public:
    Computer(std::string sn, int ram) : Device(sn), ramGB(ram) {
        std::cout << "[Computer Constructor] Computer with " << ramGB << "GB RAM created." << std::endl;
    }
    ~Computer() {
        std::cout << "[Computer Destructor] Computer destroyed." << std::endl;
    }
};

// Right Branch: Console inherits from Device
class Console : virtual public Device {
protected:
    std::string gpuModel;

public:
    Console(std::string sn, std::string gpu) : Device(sn), gpuModel(gpu) {
        std::cout << "[Console Constructor] Console with " << gpuModel << " GPU created." << std::endl;
    }
    ~Console() {
        std::cout << "[Console Destructor] Console destroyed." << std::endl;
    }
};

// Bottom of Diamond: GamingRig inherits from both Computer and Console
// Multiple Inheritance + Diamond Problem resolution!
class GamingRig : public Computer, public Console {
private:
    int powerSupplyWatts;

public:
    // IMPORTANT NOTE: In C++ virtual inheritance, the most derived class (GamingRig) 
    // is responsible for directly calling the constructor of the Virtual Base (Device).
    // The calls to Device(sn) in Computer and Console are completely ignored!
    GamingRig(std::string sn, int ram, std::string gpu, int psu)
        : Device(sn), Computer(sn, ram), Console(sn, gpu), powerSupplyWatts(psu) {
        std::cout << "[GamingRig Constructor] Ultimate Gaming Rig (" << powerSupplyWatts << "W) created." << std::endl;
    }
    
    ~GamingRig() {
        std::cout << "[GamingRig Destructor] Ultimate Gaming Rig destroyed." << std::endl;
    }

    void showSystemSpecs() {
        std::cout << "\n=== SYSTEM SPECIFICATIONS ===" << std::endl;
        // serialNumber is accessible directly without ambiguity because of virtual inheritance!
        // If we didn't use 'virtual', we would have to type 'Computer::serialNumber' or 'Console::serialNumber'.
        std::cout << "Serial Number : " << serialNumber << std::endl; 
        std::cout << "System Memory : " << ramGB << " GB DDR5" << std::endl;
        std::cout << "Graphics Card : " << gpuModel << std::endl;
        std::cout << "Power Supply  : " << powerSupplyWatts << " Watts" << std::endl;
        std::cout << "=============================" << std::endl;
    }
};

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "   Module 04: Inheritance hierarchies   " << std::endl;
    std::cout << "========================================" << std::endl << std::endl;

    // 1. Single & Multilevel Inheritance + Execution Order
    std::cout << "--- 1. Single & Multilevel Constructor Order ---" << std::endl;
    {
        std::cout << "Instantiating GoldenRetriever..." << std::endl;
        GoldenRetriever retriever; // Calls Animal -> Dog -> GoldenRetriever constructors
        
        std::cout << "\nExercising inherited behaviors:" << std::endl;
        retriever.eat();       // Inherited from Animal
        retriever.bark();      // Inherited from Dog
        retriever.playFetch(); // Declared in GoldenRetriever
        
        std::cout << "\nExiting block: Destructors will run in reverse order..." << std::endl;
    } // Calls GoldenRetriever -> Dog -> Animal destructors
    std::cout << "Block exited successfully." << std::endl << std::endl;

    // 2. The Diamond Problem & Virtual Inheritance Demo
    std::cout << "--- 2. Solving Diamond Problem via Virtual Inheritance ---" << std::endl;
    {
        std::cout << "Instantiating GamingRig (Diamond Inheritance)..." << std::endl;
        // Trigger construction of Device, then Computer, then Console, then GamingRig.
        // Device is constructed ONLY ONCE!
        GamingRig rig("GR-9988X", 64, "NVIDIA RTX 5090", 1200);

        rig.showSystemSpecs();

        std::cout << "\nExiting block: Destructors will run..." << std::endl;
    } // Destructors clean up in reverse order, Device is destroyed ONCE!

    std::cout << "\nProgram execution finished!" << std::endl;
    return 0;
}
