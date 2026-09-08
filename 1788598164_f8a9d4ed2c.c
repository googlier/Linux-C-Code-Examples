#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Pattern
typedef struct {
    int (*create)();
} Creator;

Creator creators[3];

int createA() {
    return 1;
}

int createB() {
    return 2;
}

int createC() {
    return 3;
}

void initializeCreators() {
    creators[0].create = createA;
    creators[1].create = createB;
    creators[2].create = createC;
}

int main() {
    srand(time(0));
    initializeCreators();

    Creator* creator = &creators[rand() % 3];
    int result = creator->create();

    Singleton* singleton = getInstance();
    singleton->value = result;

    printf("Singleton value: %d\n", singleton->value);

    return 0;
}