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
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)();
} Factory;

Factory factory = {
    .createInstance = getInstance
};

int main() {
    srand(time(NULL));

    Singleton* singleton = factory.createInstance();
    printf("Singleton value: %d\n", singleton->value);

    Singleton* anotherSingleton = factory.createInstance();
    printf("Another singleton value: %d\n", anotherSingleton->value);

    printf("Singleton instance pointer: %p\n", (void*)singleton);
    printf("Another singleton instance pointer: %p\n", (void*)anotherSingleton);

    return 0;
}