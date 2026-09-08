#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation

#define MAX_VALUE 100

static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_VALUE;
    }
    return instance;
}

// Factory Pattern Implementation

typedef struct {
    int (*getInstance)();
} SingletonFactory;

SingletonFactory factory = {getInstance};

// Main Function

int main() {
    srand(time(0));

    int *value = factory.getInstance();
    printf("Random Value: %d\n", *value);

    free(instance);

    return 0;
}