#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton *instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

// Command Design Pattern
typedef void (*Command)();

struct CommandHolder {
    Command command;
};

void executeCommand(struct CommandHolder *holder) {
    holder->command();
}

void incrementData() {
    struct Singleton *singleton = getInstance();
    singleton->data++;
}

void decrementData() {
    struct Singleton *singleton = getInstance();
    singleton->data--;
}

int main() {
    srand(time(0));

    struct CommandHolder holder;
    if (rand() % 2 == 0) {
        holder.command = incrementData;
    } else {
        holder.command = decrementData;
    }

    executeCommand(&holder);

    struct Singleton *singleton = getInstance();
    printf("Data: %d\n", singleton->data);

    free(getInstance());
    return 0;
}