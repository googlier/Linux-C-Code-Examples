#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton *s, int value) {
    s->data = value;
}

int getData(Singleton *s) {
    return s->data;
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void lightOn() {
    printf("Light is ON\n");
}

void lightOff() {
    printf("Light is OFF\n");
}

void executeCommand(Command *c) {
    c->execute();
}

int main() {
    Singleton *singleton = getInstance();
    setData(singleton, 10);

    Command onCommand = {lightOn};
    Command offCommand = {lightOff};

    executeCommand(&onCommand);
    executeCommand(&offCommand);

    return 0;
}