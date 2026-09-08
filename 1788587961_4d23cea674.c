#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand();
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number and ensure it's the same for the duration of the program

int main() {
    srand(time(NULL));
    int* randomNum = getInstance();
    printf("Random Number: %d\n", *randomNum);

    // Simulate program running for a while
    sleep(5);

    // Free the instance
    freeInstance();

    return 0;
}