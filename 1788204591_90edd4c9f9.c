#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

// SingletonInstance
static int* SingletonInstance = NULL;

// GetInstance
int* GetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = (int*)malloc(sizeof(int));
        *SingletonInstance = rand() % 100;
    }
    return SingletonInstance;
}

// Main
int main() {
    srand(time(NULL));
    int* instance1 = GetInstance();
    int* instance2 = GetInstance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    free(SingletonInstance);
    return 0;
}