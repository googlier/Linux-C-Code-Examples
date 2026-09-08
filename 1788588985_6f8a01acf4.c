#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        if (instance == NULL) {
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
    int* num = getInstance();
    printf("Random number: %d\n", *num);
    freeInstance();
    return 0;
}