#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*method)();
} Creator;

void createProductA() {
    printf("Product A Created\n");
}

void createProductB() {
    printf("Product B Created\n");
}

Creator* createFactory(int type) {
    if (type == 1) {
        static Creator factoryA;
        factoryA.method = createProductA;
        return &factoryA;
    } else {
        static Creator factoryB;
        factoryB.method = createProductB;
        return &factoryB;
    }
}

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

void executeActionA() {
    printf("Action A Executed\n");
}

void executeActionB() {
    printf("Action B Executed\n");
}

Command* createCommand(int action) {
    if (action == 1) {
        static Command cmdA;
        cmdA.execute = executeActionA;
        return &cmdA;
    } else {
        static Command cmdB;
        cmdB.execute = executeActionB;
        return &cmdB;
    }
}

int main() {
    srand(time(0));

    // Singleton
    Singleton* singleton = getInstance();
    singleton->data = 42;

    // Factory Method
    int factoryType = rand() % 2 + 1;
    Creator* creator = createFactory(factoryType);
    creator->method();

    // Command
    int commandType = rand() % 2 + 1;
    Command* command = createCommand(commandType);
    command->execute();

    return 0;
}