#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* singletonGetInstance();
void singletonDeleteInstance();
void* getInstance();

void* singletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void singletonDeleteInstance() {
    void* instance = singletonGetInstance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

void* getInstance() {
    static int instanceCount = 0;
    instanceCount++;
    return &instanceCount;
}

int main() {
    srand(time(NULL));
    int* ptr1 = (int*)getInstance();
    int* ptr2 = (int*)getInstance();

    printf("Instance 1: %d\n", *ptr1);
    printf("Instance 2: %d\n", *ptr2);

    int* singletonPtr = (int*)singletonGetInstance();
    singletonDeleteInstance();

    int* newSingletonPtr = (int*)singletonGetInstance();
    printf("New Singleton Instance: %d\n", *newSingletonPtr);

    return 0;
}