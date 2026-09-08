#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int *getSingletonInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    int *singletonInstance = getSingletonInstance();
    printf("Singleton Instance Value: %d\n", *singletonInstance);
    return 0;
}