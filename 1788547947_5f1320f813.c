#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(void);
} FactoryMethod;

int createRandomNumber(void) {
    return rand() % 100;
}

FactoryMethod factory = {createRandomNumber};

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int randomNumber = factory.create();
    printf("Random Number: %d\n", randomNumber);

    return 0;
}