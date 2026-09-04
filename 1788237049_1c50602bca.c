#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        *instance = rand() % 100;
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
    srand(time(NULL));
    int *data = getInstance();
    printf("Random number: %d\n", *data);
    freeInstance();
    return 0;
}