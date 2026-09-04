#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Factory Method
typedef struct {
    int (*execute)(int);
} Command;

Command* createCommand(int value) {
    Command* cmd = (Command*)malloc(sizeof(Command));
    cmd->execute = (value % 2 == 0) ? &add : &subtract;
    return cmd;
}

int add(int a) {
    return a + 10;
}

int subtract(int a) {
    return a - 5;
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    Command* cmd = createCommand(value);
    int result = cmd->execute(value);
    printf("Value: %d, Result: %d\n", value, result);
    free(cmd);
    return 0;
}