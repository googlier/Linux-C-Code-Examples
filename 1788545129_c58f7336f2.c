#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int *instance = NULL;
static int value = 0;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = value;
    }
    return instance;
}

void setValue(int v) {
    value = v;
    if (instance != NULL) {
        *instance = value;
    }
}

int main() {
    srand(time(NULL));
    setValue(rand() % 100);
    int *singleton = getInstance();
    printf("Singleton value: %d\n", *singleton);
    setValue(rand() % 100);
    printf("Updated singleton value: %d\n", *singleton);
    free(instance);
    return 0;
}