#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    Singleton* (*createInstance)(int);
} Factory;

Factory factory = {
    .createInstance = getInstance
};

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void executeSingleton(void) {
    Singleton* instance = factory.createInstance(42);
    printf("Data from Singleton: %d\n", instance->data);
}

Command command = {
    .execute = executeSingleton
};

int main() {
    srand(time(NULL));
    int commandCount = rand() % 5 + 1;

    for (int i = 0; i < commandCount; i++) {
        command.execute();
    }

    return 0;
}