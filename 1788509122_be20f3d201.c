#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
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
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", getValue(singleton));
    setValue(singleton, 50);
    printf("Updated Value: %d\n", getValue(singleton));
    return 0;
}