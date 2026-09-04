#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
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

    int *value = getInstance();
    printf("Random Value: %d\n", *value);

    freeInstance();
    return 0;
}