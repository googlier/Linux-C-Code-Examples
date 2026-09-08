#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()
#define SINGLETON_DESTROY deleteInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
    ~Singleton() {}

public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

    static void deleteInstance() {
        if (instance != nullptr) {
            delete instance;
            instance = nullptr;
        }
    }

    void doSomething() {
        printf("Singleton instance is doing something.\n");
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        SINGLETON_INSTANCE->doSomething();
    } else {
        SINGLETON_DESTROY;
    }

    return 0;
}