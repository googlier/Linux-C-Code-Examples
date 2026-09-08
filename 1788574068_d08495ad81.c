#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        *instance = rand() % MAX;
    }
    return instance;
}

int main() {
    srand(time(0));
    int *value = getInstance();
    printf("Random Value: %d\n", *value);
    free(instance);
    return 0;
}