#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->value;
}

int main() {
    srand(time(NULL));
    int value = getValue();
    printf("Random Value: %d\n", value);
    return 0;
}