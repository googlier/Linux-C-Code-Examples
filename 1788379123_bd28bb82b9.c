#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject(int data) {
    if (pool_index < MAX_OBJECTS) {
        Object* obj = &object_pool[pool_index++];
        obj->data = data;
        return obj;
    } else {
        printf("Object pool is full!\n");
        return NULL;
    }
}

void returnObject(Object* obj) {
    if (obj >= object_pool && obj < object_pool + MAX_OBJECTS) {
        pool_index--;
    }
}

// Problem: Implement a simple command pattern to execute commands
typedef struct {
    void (*execute)();
} Command;

void lightOn() {
    printf("Light is ON\n");
}

void lightOff() {
    printf("Light is OFF\n");
}

Command createLightOnCommand() {
    Command cmd;
    cmd.execute = lightOn;
    return cmd;
}

Command createLightOffCommand() {
    Command cmd;
    cmd.execute = lightOff;
    return cmd;
}

int main() {
    srand(time(NULL));

    Command commands[10];
    for (int i = 0; i < 10; i++) {
        if (rand() % 2 == 0) {
            commands[i] = createLightOnCommand();
        } else {
            commands[i] = createLightOffCommand();
        }
    }

    for (int i = 0; i < 10; i++) {
        commands[i].execute();
    }

    return 0;
}