#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
int instance_count = 0;

// Function to get the singleton instance
int* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        instance_count++;
        return (int*)malloc(sizeof(int));
    } else {
        return NULL;
    }
}

// Function to simulate a random programming problem
void randomProgrammingProblem() {
    int* instance = getInstance();
    if (instance != NULL) {
        *instance = rand() % 100;
        printf("Random number generated: %d\n", *instance);
        free(instance);
    } else {
        printf("Singleton instance limit reached\n");
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        randomProgrammingProblem();
    }
    return 0;
}