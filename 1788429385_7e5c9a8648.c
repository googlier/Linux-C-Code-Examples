#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getRandomValue)();
} RandomGenerator;

RandomGenerator* randomGeneratorInstance = NULL;

RandomGenerator* getRandomGeneratorInstance() {
    if (randomGeneratorInstance == NULL) {
        randomGeneratorInstance = (RandomGenerator*)malloc(sizeof(RandomGenerator));
        randomGeneratorInstance->value = 0;
        randomGeneratorInstance->getRandomValue = getRandomValue;
    }
    return randomGeneratorInstance;
}

int getRandomValue() {
    return rand() % 100;
}

// Command Pattern
typedef struct {
    void (*execute)();
} Command;

void executeRandomValue() {
    RandomGenerator* generator = getRandomGeneratorInstance();
    generator->value = generator->getRandomValue();
    printf("Random Value: %d\n", generator->value);
}

Command* createCommand() {
    Command* command = (Command*)malloc(sizeof(Command));
    command->execute = executeRandomValue;
    return command;
}

int main() {
    srand(time(0));
    Command* command = createCommand();
    command->execute();
    free(command);
    return 0;
}