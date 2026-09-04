#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonInstanceName instance

#define SingletonInterface void createInstance(); void getInstance(); void doSomething();

class Singleton {
private:
    static Singleton *SingletonInstanceName;

    Singleton() {}

public:
    SingletonInterface
};

Singleton *SingletonInstanceName = NULL;

void Singleton::createInstance() {
    if (SingletonInstanceName == NULL) {
        SingletonInstanceName = new Singleton();
    }
}

void Singleton::getInstance() {
    if (SingletonInstanceName == NULL) {
        createInstance();
    }
}

void Singleton::doSomething() {
    printf("Singleton instance doing something\n");
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 10;

    if (randomNumber < 5) {
        Singleton::getInstance();
        Singleton::doSomething();
    } else {
        printf("Singleton instance not created\n");
    }

    return 0;
}