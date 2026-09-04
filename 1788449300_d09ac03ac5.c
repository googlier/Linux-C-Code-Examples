#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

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
        printf("Doing something\n");
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    int randomNumber = rand() % 2;

    if (randomNumber == 0) {
        INSTANCE->doSomething();
    } else {
        printf("Doing nothing\n");
    }

    return 0;
}