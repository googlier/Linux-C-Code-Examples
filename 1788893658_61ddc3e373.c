#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

class Singleton {
private:
    static Singleton* instance;
    int value;

    Singleton() {
        value = rand() % MAX_VALUE;
    }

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

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));

    Singleton* singleton = Singleton::getInstance();
    int randomValue = singleton->getValue();

    printf("Random Value: %d\n", randomValue);

    return 0;
}