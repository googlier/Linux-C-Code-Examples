#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(void);
} FactoryMethod;

void createObject1(void) {
    printf("Object 1 created\n");
}

void createObject2(void) {
    printf("Object 2 created\n");
}

FactoryMethod factoryMethods[] = {
    {createObject1},
    {createObject2}
};

// Command Design Pattern
typedef struct {
    void (*execute)(void);
} Command;

void executeAction(void) {
    int randomIndex = rand() % 2;
    factoryMethods[randomIndex].create();
}

int main(void) {
    srand(time(0));

    Singleton* singletonInstance = getInstance(42);
    printf("Singleton Data: %d\n", singletonInstance->data);

    Command command = {executeAction};
    command.execute();

    return 0;
}