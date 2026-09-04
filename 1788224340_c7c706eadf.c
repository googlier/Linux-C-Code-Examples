#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if(instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function that returns a random number between 1 and 100 using the Singleton Design Pattern

int getRandomNumber() {
    return *getInstance();
}

int main() {
    srand(time(0)); // Seed for random number generation
    int number = getRandomNumber();
    printf("Random Number: %d\n", number);
    freeInstance();
    return 0;
}