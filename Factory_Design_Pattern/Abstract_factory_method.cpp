/*
Abstract Factory Pattern
Definition
Abstract Factory provides an interface for creating families of related or dependent objects without specifying their concrete classes.
Main idea
Instead of creating just one product category, the factory creates multiple related product categories.
Why do we need it?
Imagine a restaurant supports two brands:

SinghBurger
- Singh-style Burger
- Singh-style Garlic Bread
KingBurger
- King-style Burger
- King-style Garlic Bread
We want the products to belong to the same family.

An Abstract Factory ensures that the selected factory creates the corresponding family of products.
Structure
Component	Responsibility
Abstract Products	Interfaces for different product categories.
Concrete Products	Specific implementations of each category.
Abstract Factory	Declares creation methods for all product categories.
Concrete Factories	Create a compatible family of products.
Client	Uses products through abstract interfaces.

implementation mapping
Component	Class
Abstract Factory	MealFactory
Concrete Factory 1	SinghBurger
Concrete Factory 2	KingBurger
Abstract Product 1	Burger
Abstract Product 2	GarlicBread
Concrete Products	BasicBurger, BasicGarlicBread, BasicWheatBurger, etc.
Working
1. Client selects a concrete factory.
2. The selected factory determines the product family.
3. Client requests the first product.
4. Factory creates the corresponding concrete product.
5. Client requests another product.
6. The same factory creates another product from its family.
7. Client uses both through their abstract interfaces.
Advantages
- Ensures consistency among related products.
- Hides concrete product implementations.
- Makes switching between product families easier.
- Reduces coupling between client and concrete classes.
Disadvantages
- Adding a new product family requires a new concrete factory.
- Adding a new product category requires modifying all concrete factories.
- Introduces more interfaces and classes.
When to use?
When your application needs multiple families of related objects and should be able to switch between those families.
Real-world examples
Application	Abstract Factory example
Cross-platform UI	WindowsFactory and MacFactory
Database drivers	Database-specific connection and command families
Themes	LightThemeFactory and DarkThemeFactory
Cloud infrastructure	AWS and Azure resource families
*/

#include <iostream>

using namespace std;

// Product 1 --> Burger
class Burger {
public:
    virtual void prepare() = 0;  // Pure virtual function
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

// Product 2 --> GarlicBread
class GarlicBread {
public:
    virtual void prepare() = 0;
};

class BasicGarlicBread : public GarlicBread {
public:
    void prepare() override {
        std::cout << "Preparing Basic Garlic Bread with butter and garlic!\n";
    }
};

class CheeseGarlicBread : public GarlicBread {
public:
    void prepare() override {
        std::cout << "Preparing Cheese Garlic Bread with extra cheese and butter!\n";
    }
};

class BasicWheatGarlicBread : public GarlicBread {
public:
    void prepare() override {
        std::cout << "Preparing Basic Wheat Garlic Bread with butter and garlic!\n";
    }
};

class CheeseWheatGarlicBread : public GarlicBread {
public:
    void prepare() override {
        std::cout << "Preparing Cheese Wheat Garlic Bread with extra cheese and butter!\n";
    }
};

// Factory and its concretions
class MealFactory {
public:
    virtual Burger* createBurger(string& type) = 0;
    virtual GarlicBread* createGarlicBread(string& type) = 0;
};

class SinghBurger : public MealFactory {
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

    GarlicBread* createGarlicBread(string& type) override {
        if (type == "basic") {
            return new BasicGarlicBread();
        } else if (type == "cheese") {
            return new CheeseGarlicBread();
        } 
        else {
            cout << "Invalid Garlic bread type! " << endl;
            return nullptr;
        }
    }
};

class KingBurger : public MealFactory {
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

    GarlicBread* createGarlicBread(string& type) override {
        if (type == "basic") {
            return new BasicWheatGarlicBread();
        } else if (type == "cheese") {
            return new CheeseWheatGarlicBread();
        } 
        else {
            cout << "Invalid Garlic bread type! " << endl;
            return nullptr;
        }
    }
};

int main() {
    string burgerType = "basic";
    string garlicBreadType = "cheese";

    MealFactory* mealFactory = new KingBurger();

    Burger* burger = mealFactory->createBurger(burgerType);
    GarlicBread* garlicBread = mealFactory->createGarlicBread(garlicBreadType);

    burger->prepare();
    garlicBread->prepare();

    return 0;
}


/*
Factory vs Strategy — Most Important Comparison
Feature	Factory	Strategy
Main intention	Object creation	Behaviour selection
Main question	Which object should I create?	Which behaviour should I execute?
Focus	Instantiation	Algorithm
Main participants	Factory, Product, Client	Context, Strategy
Polymorphism	Often used	Used
Typical example	Burger creation	Payment processing
Runtime change	Selects objects/configurations	Switches algorithms
*/