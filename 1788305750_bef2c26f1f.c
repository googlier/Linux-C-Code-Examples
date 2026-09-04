#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getSingleton() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA() {
    printf("Executing strategy A\n");
}

void strategyB() {
    printf("Executing strategy B\n");
}

Strategy strategies[] = { { strategyA }, { strategyB } };

// Command Design Pattern
typedef struct Command {
    void (*execute)(void);
} Command;

void commandExecute(Command* cmd) {
    if (cmd != NULL && cmd->execute != NULL) {
        cmd->execute();
    }
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getSingleton();
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    }

    int strategyIndex = rand() % 2;
    Strategy* strategy = &strategies[strategyIndex];
    Command command = { strategy->execute };
    commandExecute(&command);

    return 0;
}