#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void setValue(int val) {
    getInstance()->value = val;
}

int getValue() {
    return getInstance()->value;
}

// Command Design Pattern
typedef void (*Command)();

struct CommandWrapper {
    Command cmd;
    CommandWrapper(Command c) : cmd(c) {}
};

void executeCommand(CommandWrapper* wrapper) {
    wrapper->cmd();
}

int main() {
    srand(time(NULL));

    struct CommandWrapper wrapper1([]() {
        setValue(rand() % 100);
    });

    struct CommandWrapper wrapper2([]() {
        printf("Value: %d\n", getValue());
    });

    executeCommand(&wrapper1);
    executeCommand(&wrapper2);

    return 0;
}