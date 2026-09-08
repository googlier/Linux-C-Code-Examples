#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

Factory factories[2];

void createFactory1() {
    printf("Factory 1 created\n");
}

void createFactory2() {
    printf("Factory 2 created\n");
}

int main() {
    srand(time(0));
    factories[0].create = createFactory1;
    factories[1].create = createFactory2;

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    int factoryIndex = rand() % 2;
    factories[factoryIndex].create();

    return 0;
}