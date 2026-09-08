#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int val) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = val;
    }
    return instance;
}

// Command Pattern
typedef void (*CommandFunc)(int);

struct Command {
    CommandFunc func;
    int val;
};

void executeCommand(struct Command* cmd) {
    if (cmd != NULL) {
        cmd->func(cmd->val);
    }
}

void increment(int val) {
    struct Singleton* singleton = Singleton::getInstance(val);
    singleton->value++;
    printf("Singleton value incremented to: %d\n", singleton->value);
}

int main() {
    srand(time(0));

    int randomValue = rand() % 100;
    struct Command* command = (struct Command*)malloc(sizeof(struct Command));
    command->func = increment;
    command->val = randomValue;

    executeCommand(command);

    return 0;
}