#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* singleton = getInstance();
    singleton->data = rand() % 100;
}

Factory factory = {createSingleton};

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void executeFactory() {
    factory.create();
}

Command command = {executeFactory};

int main() {
    srand(time(NULL));
    command.execute();
    Singleton* singleton = getInstance();
    printf("Data: %d\n", singleton->data);
    return 0;
}