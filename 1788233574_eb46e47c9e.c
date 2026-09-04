#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE static

INSTANCE int* getInstance() {
    static int* instance = NULL;
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0)); // Seed for random number generation

    int* singleton = getInstance();
    printf("Singleton Value: %d\n", *singleton);

    return 0;
}