#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton
typedef struct INSTANCE {
    int value;
    struct INSTANCE *instance;
} INSTANCE;

INSTANCE* getInstance() {
    static INSTANCE *instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE*)malloc(sizeof(INSTANCE));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createInstance() {
    INSTANCE *instance = getInstance();
    printf("Instance value: %d\n", instance->value);
}

Factory factory = {createInstance};

int main() {
    srand(time(NULL));
    factory.create();
    return 0;
}