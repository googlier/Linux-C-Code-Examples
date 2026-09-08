#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

Factory* createFactory() {
    static Factory factory = { .create = getInstance };
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Singleton* singleton = factory->create(0);

    int randomValue = rand() % ARRAY_SIZE;

    if (randomValue == 0) {
        singleton->value = 10;
    } else if (randomValue == 1) {
        singleton->value = 20;
    } else {
        singleton->value = 30;
    }

    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}