#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Command design pattern
typedef struct {
    void (*execute)(void);
} Command;

void executeIncrement() {
    Singleton* instance = getInstance();
    instance->value++;
    printf("Value: %d\n", instance->value);
}

Command incrementCommand = { executeIncrement };

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    getInstance()->value = randomValue;

    Command* commandArray[5];
    for (int i = 0; i < 5; i++) {
        if (rand() % 2 == 0) {
            commandArray[i] = &incrementCommand;
        } else {
            commandArray[i] = NULL;
        }
    }

    for (int i = 0; i < 5; i++) {
        if (commandArray[i] != NULL) {
            commandArray[i]->execute();
        }
    }

    return 0;
}