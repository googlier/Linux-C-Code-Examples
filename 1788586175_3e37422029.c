#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}

public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }

    void doSomething() {
        printf("Singleton instance doing something\n");
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(NULL));

    // Randomly choose a design pattern: Singleton
    if (rand() % 2 == 0) {
        SINGLETON_INSTANCE->doSomething();
    } else {
        printf("No operation chosen\n");
    }

    return 0;
}