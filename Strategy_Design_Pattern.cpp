#include<iostream>
using namespace std;
// Strategy Design Pattern is used to define a family of algorithms, put them in separate classes so that they can be changed at run time.
// Encapsulate what viaries adn keep it separate from what stays the same. It allows the behavior of an object to be changed at runtime without changing the class of the object.
// solution to inheritance problem is not inheritance but in composition. Instead of inheriting behavior, we can compose it from different classes that implement the same interface. This allows us to change the behavior of an object at runtime by changing the composed objects.
// Code to interface and not to concrete implementation. This allows us to change the behavior of an object at runtime by changing the composed objects.
// DRY - Do not repeat yourself. The strategy pattern allows us to avoid code duplication by encapsulating the behavior in separate classes and reusing them across different contexts.

// Strategy interface for walking behavior
class WalkableRobot {
public:
    virtual void walk() = 0;
    virtual ~WalkableRobot() = default;
};
// Concrete implementaion of walking behavior
class NormalWalk : public WalkableRobot {
public:
    void walk() override {
        cout << "Walking normally." << endl;
    }
};

class Nowalk : public WalkableRobot {
public:
    void walk() override {
        cout << "I can't walk." << endl;
    }
};

class talkableRobot {
public:
    virtual void talk() = 0;
    virtual ~talkableRobot() = default;
};

class NormalTalk : public talkableRobot {
public: 
    void talk() override {
        cout << "Talking normally." << endl;
    }
};

class Notalk : public talkableRobot {
public:        
    void talk() override {
        cout << "I can't talk." << endl;
    }
};

class flyableRobot {
public:
    virtual void fly() = 0;
    virtual ~flyableRobot() = default;
};  

class NormalFly : public flyableRobot {
public:
    void fly() override {
        cout << "Flying normally." << endl;
    }
};

class Nofly : public flyableRobot {
public:
    void fly() override {
        cout << "I can't fly." << endl;
    }
};

//  Robot class which uses the strategy pattern to change its behavior at runtime
class Robot {
protected:
    WalkableRobot* walkBehavior;
    talkableRobot* talkBehavior;
    flyableRobot* flyBehavior;
public:
    Robot(WalkableRobot* walk, talkableRobot* talk, flyableRobot* fly) 
     {
        this->walkBehavior = walk;
        this->talkBehavior = talk;
        this->flyBehavior = fly;
     }

    void Walk() {
        walkBehavior->walk();
    }

    void Talk() {
        talkBehavior->talk();
    }

    void Fly() {
        flyBehavior->fly();
    }
    virtual void protection() = 0;
};

// Concrete Robot classes with different behaviors
class CompanionRobot : public Robot {
public: 
    CompanionRobot(WalkableRobot* walk, talkableRobot* talk, flyableRobot* fly) 
        : Robot(walk, talk, fly) {}

    void protection() override {
        cout << "Companion Robot is protecting you." << endl;
    }
};

class WorkerRobot : public Robot {
public: 
    WorkerRobot(WalkableRobot* walk, talkableRobot* talk, flyableRobot* fly) 
        : Robot(walk, talk, fly) {}

    void protection() override {
        cout << "Worker Robot is working for you." << endl;
    }
};

int main()
{
    Robot* robot1 = new CompanionRobot(new NormalWalk(), new NormalTalk(), new Nofly());
    robot1->Walk();
    robot1->Talk();
    robot1->Fly();
    robot1->protection();
    Robot* robot2 = new WorkerRobot(new Nowalk(), new Notalk(), new NormalFly());
    robot2->Walk();
    robot2->Talk();
    robot2->Fly();
    robot2->protection();
    return 0;

}
