#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonCreate(void (*init)(void), void (*destroy)(void*), void* (*getInstance)(void)) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        init();
    }
    return instance;
}

void SingletonDestroy(void* instance, void (*destroy)(void*)) {
    destroy(instance);
    free(instance);
}

void SingletonInit(void) {
    printf("Singleton Initialized\n");
}

void SingletonDestroyInstance(void* instance) {
    printf("Singleton Destroyed\n");
}

void* SingletonGetInstance(void) {
    return SingletonCreate(SingletonInit, SingletonDestroyInstance, SingletonGetInstance);
}

int main() {
    void* singletonInstance = SingletonGetInstance();
    printf("Singleton Instance: %p\n", singletonInstance);
    SingletonDestroy(singletonInstance, SingletonDestroyInstance);
    return 0;
}