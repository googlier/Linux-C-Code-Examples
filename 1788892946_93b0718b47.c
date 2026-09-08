#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int count = 0;
    if (instance == NULL && count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        count++;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*create)(void);
} FactoryMethod;

void createSingleton(void) {
    Singleton* instance = getInstance();
    printf("Singleton data: %d\n", instance->data);
}

FactoryMethod* getFactoryMethod() {
    static FactoryMethod factoryMethod;
    static int initialized = 0;
    if (!initialized) {
        factoryMethod.create = createSingleton;
        initialized = 1;
    }
    return &factoryMethod;
}

// Client Code
int main() {
    srand(time(NULL));

    FactoryMethod* factoryMethod = getFactoryMethod();
    factoryMethod->create();

    return 0;
}