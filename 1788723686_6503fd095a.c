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

int main() {
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
        printf("Value: %d\n", singleton1->value);
    } else {
        printf("Singleton pattern failed\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}