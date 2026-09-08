#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(Singleton* singleton, int value) {
    singleton->value = value;
}

int getValue(Singleton* singleton) {
    return singleton->value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    setValue(singleton, 42);
    printf("Singleton Value: %d\n", getValue(singleton));

    Singleton* anotherSingleton = getInstance();
    printf("Another Singleton Value: %d\n", getValue(anotherSingleton));

    if (singleton == anotherSingleton) {
        printf("Both point to the same instance\n");
    } else {
        printf("Different instances\n");
    }

    free(singleton);
    return 0;
}