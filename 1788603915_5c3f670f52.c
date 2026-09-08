#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassNameInstance SingletonInstance

class Singleton {
    static Singleton *instance;
    int value;
    Singleton() : value(rand()) {}
public:
    static Singleton *getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    int getValue() {
        return value;
    }
};
Singleton *Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    Singleton *singletonInstance = Singleton::getInstance();
    printf("Singleton value: %d\n", singletonInstance->getValue());
    return 0;
}