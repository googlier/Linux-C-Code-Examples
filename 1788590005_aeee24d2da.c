#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Command Design Pattern
typedef void (*Command)();

void executeCommand(Command cmd) {
    cmd();
}

void printData() {
    struct Singleton* s = Singleton::getInstance();
    printf("Data: %d\n", s->data);
}

int main() {
    srand(time(NULL));

    Command cmd = printData;
    executeCommand(cmd);

    return 0;
}