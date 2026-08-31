#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_VALUE;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and keep track of the maximum value seen so far.

int main() {
    srand(time(0));
    int* max_value = getInstance();

    for (int i = 0; i < 10; i++) {
        int random_number = rand() % MAX_VALUE + 1;
        if (*max_value < random_number) {
            *max_value = random_number;
        }
    }

    printf("Maximum value seen: %d\n", *max_value);
    destroyInstance();

    return 0;
}