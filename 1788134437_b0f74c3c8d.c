```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Command Pattern
typedef struct {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd && cmd->execute) {
        cmd->execute();
    }
}

void printRandomNumber() {
    Singleton* instance = getInstance();
    printf("Random Number: %d\n", instance->data);
}

int main() {
    srand(time(0));

    Command cmd;
    cmd.execute = printRandomNumber;

    commandExecute(&cmd);

    return 0;
}
```