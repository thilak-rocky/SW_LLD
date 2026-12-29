#include<iostream>
using namespace std;
class Singleton {
private:
    static Singleton* instance;
    Singleton(){
        cout<<"Singleton Contructor called. New object created."<<endl;
    }
public:
    static Singleton* getInstance(){
        if(instance == nullptr){
            instance = new Singleton();
        }
        return instance;
    }
};
Singleton* Singleton::instance = nullptr;

int main() {

    // Singleton pattern ensures that a class has only one instance and provides a global point of access to it.
    // It is used when we want to restrict the instantiation of a class to one object.
    // It is used when we want to control access to some shared resource, such as a database or a file.
    // It is used when we want to provide a global point of access to some resource, such as a configuration file or a logging service.
    // It is used when we want to ensure that a class has only one instance and provide a global point of access to it.
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();
    cout<<(s1==s2)<<endl;
    return 0;
}

/*
But in Multithreaded environment, if two threads call getInstance() at the same time, they may both create a new instance of Singleton, which violates the singleton pattern. To avoid this, we can use a mutex to synchronize access to the getInstance() method.
*/