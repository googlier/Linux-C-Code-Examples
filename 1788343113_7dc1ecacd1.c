#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        *instance = rand() % MAX_SIZE;
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

void printInstance() {
    int* value = getInstance();
    printf("Instance value: %d\n", *value);
}

int main() {
    srand(time(NULL));
    printInstance();
    releaseInstance();
    return 0;
}