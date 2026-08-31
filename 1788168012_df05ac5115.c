#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton* instance[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->data = rand() % 100;
    }
    return instance[0];
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} FactoryMethod;

int createSingletonInstance(int data) {
    Singleton* singleton = getInstance();
    singleton->data = data;
    return singleton->data;
}

FactoryMethod* factoryMethod = &(FactoryMethod){.create = createSingletonInstance};

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    int result = factoryMethod->create(data);
    printf("Singleton data: %d\n", result);
    return 0;
}