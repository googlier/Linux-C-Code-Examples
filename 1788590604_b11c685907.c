#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    int num = rand() % 100;
    Singleton* singletonInstance = getInstance(num);

    printf("Singleton Value: %d\n", singletonInstance->value);

    return 0;
}