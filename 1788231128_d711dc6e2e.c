#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*createInstance)();
} Factory;

void createSingletonInstance() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

Factory factory = {
    .createInstance = createSingletonInstance
};

int main() {
    srand(time(NULL));
    factory.createInstance();
    return 0;
}