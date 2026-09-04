#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to manage a global counter
typedef struct {
    int count;
} Counter;

Counter* getCounter() {
    static Counter* instance = NULL;
    if (instance == NULL) {
        instance = (Counter*)malloc(sizeof(Counter));
        instance->count = 0;
    }
    return instance;
}

void incrementCounter() {
    Counter* counter = getCounter();
    counter->count++;
}

void printCounter() {
    Counter* counter = getCounter();
    printf("Counter: %d\n", counter->count);
}

int main() {
    srand(time(NULL));
    int random_operations = rand() % 10 + 1; // Random number of operations between 1 and 10

    for (int i = 0; i < random_operations; i++) {
        if (rand() % 2 == 0) {
            incrementCounter();
        } else {
            printCounter();
        }
    }

    return 0;
}