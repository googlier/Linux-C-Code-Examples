#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int *instance = NULL;

int *getInstance() {
    if (instance == NULL) {
        instance = (int *)malloc(sizeof(int));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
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
    srand(time(NULL));
    
    int *num1 = getInstance();
    int *num2 = getInstance();
    
    printf("Random number 1: %d\n", *num1);
    printf("Random number 2: %d\n", *num2);
    
    destroyInstance();
    
    return 0;
}