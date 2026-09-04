#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*createInstance)();
} Creator;

void createSingletonInstance() {
    getInstance();
}

Creator* getCreator() {
    static Creator creator = {createSingletonInstance};
    return &creator;
}

int main() {
    srand(time(0));
    Creator* creator = getCreator();
    creator->createInstance();
    printf("Singleton value: %d\n", getInstance()->value);
    return 0;
}