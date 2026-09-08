#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand();
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} Factory;

int createObject1() {
    return 10;
}

int createObject2() {
    return 20;
}

Factory factories[] = {
    {createObject1},
    {createObject2}
};

int main() {
    srand(time(NULL));

    // Using Singleton
    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    // Using Factory
    int choice = rand() % 2;
    int result = factories[choice].create();
    printf("Factory result: %d\n", result);

    return 0;
}