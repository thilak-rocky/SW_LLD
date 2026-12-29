#include<iostream>
#include<mutex>
using namespace std;
class Singleton {
private:
    static Singleton* instance;
    static mutex mtx; // Mutex for thread safety
    Singleton(){
        cout<<"Singleton Contructor called. New object created."<<endl;
    }
public:
    static Singleton* getInstance(){
        if(instance == nullptr){
            lock_guard<mutex> lock(mtx); // Lock the mutex to ensure thread safety
            if(instance == nullptr){ // Double-check locking
                instance = new Singleton();
            }
        }
        return instance;
    }
};
Singleton* Singleton::instance = nullptr;
mutex Singleton::mtx;

int main() {
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();
    cout<<(s1==s2)<<endl;
    return 0;
}

