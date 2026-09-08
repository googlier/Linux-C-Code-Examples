#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCES) {
        instanceCount++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*operation)();
} Creator;

typedef struct {
    void performOperation() {
        printf("Operation performed!\n");
    }
} ConcreteCreator;

Creator* createCreator() {
    ConcreteCreator* creator = (ConcreteCreator*)malloc(sizeof(ConcreteCreator));
    return (Creator*)creator;
}

int main() {
    srand(time(NULL));

    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    Creator* creator = createCreator();
    creator->operation = creator->performOperation;
    creator->operation();

    free(creator);
    return 0;
}