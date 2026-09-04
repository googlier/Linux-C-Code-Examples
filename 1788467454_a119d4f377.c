#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

static int instance = -1;

int getInstance() {
    if (instance == -1) {
        instance = rand() % (MAX_VALUE + 1);
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    int value = getInstance();
    printf("Random value: %d\n", value);

    return 0;
}