#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static int* instance = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
        instance_count++;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        instance_count = 0;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance.

int main() {
    srand(time(NULL));
    int* number = getInstance();
    printf("Random Number: %d\n", *number);
    freeInstance();
    return 0;
}