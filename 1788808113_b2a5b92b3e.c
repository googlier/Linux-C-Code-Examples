#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

void destroyInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0)); // Seed for random number generation

    int* singletonInstance = getInstance();
    printf("Singleton instance value: %d\n", *singletonInstance);

    destroyInstance();

    return 0;
}