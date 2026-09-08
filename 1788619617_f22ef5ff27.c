#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON getInstance()

class Singleton {
private:
    static Singleton* instance;
    int value;

    Singleton() : value(rand()) {}

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getValue() {
        return value;
    }
};

int main() {
    srand(time(0));
    Singleton* singleton = SINGLETON;
    printf("Singleton Value: %d\n", singleton->getValue());
    return 0;
}