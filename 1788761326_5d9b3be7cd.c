#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_INSTANCE() ((Singleton*)Singleton::getInstance())

typedef struct Singleton {
    int value;
    static Singleton* instance;

    Singleton() : value(0) {}
    ~Singleton() {}

    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void setValue(int val) {
        value = val;
    }

    int getValue() {
        return value;
    }
} Singleton;

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    GET_INSTANCE()->setValue(randomValue);
    printf("Random value stored in Singleton: %d\n", GET_INSTANCE()->getValue());

    return 0;
}