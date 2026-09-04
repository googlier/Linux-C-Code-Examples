#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(Class) ((Class *)Singleton<Class>::getInstance())

class Singleton {
public:
    static Singleton *getInstance() {
        if (!instance) {
            instance = new Singleton();
        }
        return instance;
    }
private:
    Singleton() {}
    static Singleton *instance;
};

Singleton *Singleton::instance = NULL;

// Problem: Generate a random number between 1 and 100 and print it

int main() {
    srand(time(NULL));
    int randomNumber = (rand() % 100) + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}