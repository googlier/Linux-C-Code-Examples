#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));

    int *numbers = getInstance();

    printf("Random numbers:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");

    freeInstance();

    return 0;
}