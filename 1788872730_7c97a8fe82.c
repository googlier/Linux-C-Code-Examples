#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL && instance < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    void (*createInstance)(int);
} Factory;

void createSingletonInstance(int data) {
    getInstance(data);
}

Factory factory = {createSingletonInstance};

// Command Design Pattern
typedef struct {
    void (*execute)(int);
} Command;

void executeFactory(int data) {
    factory.createInstance(data);
}

Command command = {executeFactory};

int main() {
    srand(time(NULL));
    int data = rand() % 100;
    command.execute(data);
    Singleton *instance = getInstance(data);
    printf("Data: %d\n", instance->data);
    return 0;
}