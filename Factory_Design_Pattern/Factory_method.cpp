/*
Factory Method Pattern
Definition
Factory Method defines an interface for creating an object but allows subclasses to decide which concrete class to instantiate.
Main idea
Instead of one factory handling all creation logic, different concrete factories implement their own creation methods.
Structure
Component	Responsibility
Product	Defines common product interface.
Concrete Products	Implement product functionality.
Creator	Declares the factory method.
Concrete Creators	Override factory method and create specific products.
Client	Uses the creator through its abstract interface.
Working
1. Client selects a concrete factory.
2. Concrete factory is accessed through the abstract factory interface.
3. Factory method is called.
4. Runtime polymorphism invokes the appropriate overridden method.
5. Concrete product is created and returned through the product interface.

Burger example
- BurgerFactory → Abstract Creator.
- SinghBurger → Concrete Creator.
- KingBurger → Concrete Creator.
- BasicBurger → Concrete Product.
- BasicWheatBurger → Concrete Product.
Why do we need inheritance here?
The abstract creator defines the creation contract:

createBurger()

Concrete creators decide how that method should work.

The client doesn't need to know the internal creation logic.
Advantages
- Moves creation responsibility to subclasses.
- Supports extensibility through new concrete creators.
- Reduces dependency on concrete products in client code.
- Supports polymorphic object creation.
Disadvantages
- Introduces additional classes.
- Can increase complexity.
- Adding new product variations may require new concrete creators.
When to use?
When different subclasses or configurations should have control over which concrete object gets created.
Important interview point
The defining feature is overridable object creation through a factory method, not merely having a class named Factory.
*/



#include <iostream>

using namespace std;

// Product Class and subclasses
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

class BasicWheatBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Basic Wheat Burger with bun, patty, and ketchup!" << endl;
    }
};

class StandardWheatBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Standard Wheat Burger with bun, patty, cheese, and lettuce!" << endl;
    }
};

class PremiumWheatBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing Premium Wheat Burger with gourmet bun, premium patty, cheese, lettuce, and secret sauce!" << endl;
    }
};


// Factory and its concretions
class BurgerFactory {
public:
    virtual Burger* createBurger(string& type) = 0;
};

class SinghBurger : public BurgerFactory {
public:
    Burger* createBurger(string& type) override {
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

class KingBurger : public BurgerFactory {
public:
    Burger* createBurger(string& type) override {
        if (type == "basic") {
            return new BasicWheatBurger();
        } else if (type == "standard") {
            return new StandardWheatBurger();
        } else if (type == "premium") {
            return new PremiumWheatBurger();
        } else {
            cout << "Invalid burger type! " << endl;
            return nullptr;
        }
    }
};

int main() {
    string type = "basic";

    BurgerFactory* myFactory = new SinghBurger();

    Burger* burger = myFactory->createBurger(type);

    burger->prepare();

    return 0;
}


