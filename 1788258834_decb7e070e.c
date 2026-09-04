#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_NUM 100

static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed the random number generator

    int *num = getInstance();
    printf("Random Number: %d\n", *num);

    free(instance);
    return 0;
}