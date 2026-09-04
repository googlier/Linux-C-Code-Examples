#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Command Design Pattern
typedef void (*Command)();

void executeCommand(Command cmd) {
    cmd();
}

void printValue() {
    int* value = getInstance();
    printf("Value: %d\n", *value);
}

int main() {
    srand(time(NULL));
    Command cmd = printValue;
    executeCommand(cmd);
    return 0;
}