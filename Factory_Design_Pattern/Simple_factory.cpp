// The central idea of the Factory Pattern: Separate object creation from the code that uses the object


/* 
1. Why do we need Factory Design Pattern?
Consider a burger application that supports Basic, Standard and Premium burgers.

Without Factory:
- The client is responsible for creating objects.
- The client needs to know about all concrete classes.
- Object-creation logic is scattered throughout the application.
- Adding new products may require modifying multiple places.
- This creates tight coupling between the client and concrete classes.
Solution: Move object-creation logic into a separate factory.
Core principle
Factory Design Pattern separates object creation from object usage.

The client requests an object without worrying about the internal instantiation process.
Benefits
1. Reduces coupling between client and concrete classes.
2. Centralizes object-creation logic.
3. Makes code easier to maintain.
4. Makes adding new creation rules easier.
5. Encourages programming to interfaces rather than implementations.
2. Important terminology
Term	Meaning
Product	Common interface for objects being created.
Concrete Product	Actual implementation of the product interface.
Factory / Creator	Responsible for creating objects.
Concrete Factory / Creator	Specific implementation of object creation.
Client	Code that requests and uses objects.
*/


/*
Simple Factory Pattern
Definition
Simple Factory centralizes object creation in a single class and decides which concrete object to instantiate based on the input or condition.
Structure
- Product: Common abstract interface.
- Concrete Products: Different implementations.
- Factory: Contains object-creation logic, usually using if-else or switch.
- Client: Requests an object from the factory.
Working
1. Client sends a product type to the factory.
2. Factory evaluates the input.
3. Factory creates the corresponding concrete object.
4. Factory returns it through the base-class interface.
5. Client invokes the object's methods.
*/
#include <iostream>

using namespace std;

class Burger {
public:
    virtual void prepare() = 0;  // Pure virtual function
    virtual ~Burger() {}  // Virtual destructor
};

class BasicBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Basic Burger with bun, patty, and ketchup!" << endl;
    }
};

class StandardBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Standard Burger with bun, patty, cheese, and lettuce!" << endl;
    }
};

class PremiumBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Premium Burger with gourmet bun, premium patty, cheese, lettuce, and secret sauce!" << endl;
    }
};

class BurgerFactory {
public:
    Burger* createBurger(string& type) {
        if (type == "basic") {
            return new BasicBurger();
        } else if (type == "standard") {
            return new StandardBurger();
        } else if (type == "premium") {
            return new PremiumBurger();
        } else {
            cout << "Invalid burger type! " << endl;
            return nullptr;
        }
    }
};

int main() {
    string type = "standard";

    BurgerFactory* myBurgerFactory = new BurgerFactory();

    Burger* burger = myBurgerFactory->createBurger(type);

    burger->prepare();

    return 0;
}


