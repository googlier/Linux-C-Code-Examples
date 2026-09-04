#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to generate a random number
static int random_number;
static int initialized = 0;

int getRandomNumber() {
    if (!initialized) {
        srand(time(NULL));
        initialized = 1;
    }
    if (random_number == 0) {
        random_number = rand() % 100 + 1;
    }
    return random_number;
}

// Factory design pattern to create different types of operations
typedef struct {
    void (*execute)();
} Operation;

void addOperation(Operation* op, void (*func)()) {
    op->execute = func;
}

void executeOperations(Operation* operations, int count) {
    for (int i = 0; i < count; i++) {
        operations[i].execute();
    }
}

void printRandomNumber() {
    printf("Random Number: %d\n", getRandomNumber());
}

void printHelloWorld() {
    printf("Hello, World!\n");
}

int main() {
    Operation operations[2];
    addOperation(&operations[0], printRandomNumber);
    addOperation(&operations[1], printHelloWorld);

    executeOperations(operations, 2);

    return 0;
}