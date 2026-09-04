#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int* instance = NULL;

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
    int* randomValue = getInstance();
    printf("Random Value: %d\n", *randomValue);
    freeInstance();
    return 0;
}