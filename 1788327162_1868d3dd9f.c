#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton instance
static int *instance = NULL;

// Singleton function
int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

// Usage of Singleton
int main() {
    srand(time(NULL));
    int *value1 = getInstance();
    int *value2 = getInstance();

    if (value1 == value2) {
        printf("Singleton pattern works! Value: %d\n", *value1);
    } else {
        printf("Singleton pattern failed!\n");
    }

    free(instance);
    return 0;
}