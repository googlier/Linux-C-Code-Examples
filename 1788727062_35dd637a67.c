#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singleton = getSingletonInstance();
    singleton->value = randomValue;

    printf("Singleton value: %d\n", singleton->value);

    return 0;
}