#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        *(int*)SingletonInstance = rand() % MAX_NUM;
    }
    return SingletonInstance;
}

void SingletonDestroy() {
    if (SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));

    int* instance1 = (int*)SingletonGetInstance();
    printf("Instance 1: %d\n", *instance1);

    int* instance2 = (int*)SingletonGetInstance();
    printf("Instance 2: %d\n", *instance2);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    SingletonDestroy();

    return 0;
}