#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
} Object;

Object* objectFactory(int id) {
    static Object objects[MAX_OBJECTS];
    static int count = 0;
    if (id >= 0 && id < MAX_OBJECTS && count < MAX_OBJECTS) {
        objects[count].id = id;
        return &objects[count++];
    }
    return NULL;
}

// Command design pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void printRandomNumber() {
    srand(time(NULL));
    int randomNumber = rand();
    printf("Random Number: %d\n", randomNumber);
}

Command* createCommand(void (*func)()) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = func;
    return cmd;
}

void executeCommand(Command* cmd) {
    if (cmd != NULL) {
        cmd->execute();
    }
}

int main() {
    Object* obj = objectFactory(1);
    if (obj != NULL) {
        printf("Object created with ID: %d\n", obj->id);
    } else {
        printf("Failed to create object\n");
    }

    Command* cmd = createCommand(printRandomNumber);
    executeCommand(cmd);
    free(cmd);

    return 0;
}