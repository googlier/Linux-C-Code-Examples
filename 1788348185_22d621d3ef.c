#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int instance = 0;

int getInstance() {
    if (instance == 0) {
        instance = 1;
        srand(time(0));
    }
    return rand();
}

// Command Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void printNumber(void) {
    printf("Number: %d\n", getInstance());
}

Command createCommand(void (*executeFunction)(void)) {
    Command cmd;
    cmd.execute = executeFunction;
    return cmd;
}

int main() {
    Command cmd = createCommand(printNumber);
    cmd.execute();
    return 0;
}