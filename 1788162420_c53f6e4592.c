#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonCreate(void* (*CreateInstance)(), void (*DestroyInstance)(void*)) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = CreateInstance();
    }
    return instance;
}

void SingletonDestroy(void* instance, void (*DestroyInstance)(void*)) {
    if (instance != NULL) {
        DestroyInstance();
        instance = NULL;
    }
}

void* CreateInstance() {
    return malloc(sizeof(int));
}

void DestroyInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int* instance1 = (int*)SingletonCreate(CreateInstance, DestroyInstance);
    int* instance2 = (int*)SingletonCreate(CreateInstance, DestroyInstance);

    *instance1 = rand() % 100;
    *instance2 = rand() % 100;

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    SingletonDestroy(instance1, DestroyInstance);
    SingletonDestroy(instance2, DestroyInstance);

    return 0;
}