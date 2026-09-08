#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonCreate(void (*init)(void*), void (*destroy)(void*), void* (*clone)(void*)) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        init(instance);
    }
    return instance;
}

void SingletonDestroy(void (*destroy)(void*), void* instance) {
    if (instance != NULL) {
        destroy(instance);
        free(instance);
        instance = NULL;
    }
}

int* SingletonClone(void* (*clone)(void*)) {
    return (int*)clone(NULL);
}

void initSingleton(void* instance) {
    *(int*)instance = rand() % MAX_NUM;
}

void destroySingleton(void* instance) {
    printf("Singleton destroyed\n");
}

void* cloneSingleton(void* instance) {
    int* cloneInstance = malloc(sizeof(int));
    if (instance != NULL) {
        *cloneInstance = *(int*)instance;
    } else {
        *cloneInstance = rand() % MAX_NUM;
    }
    return cloneInstance;
}

int main() {
    srand(time(NULL));

    int* singletonInstance = (int*)SingletonCreate(initSingleton, destroySingleton, cloneSingleton);
    printf("Singleton value: %d\n", *singletonInstance);

    int* cloneInstance = (int*)SingletonClone(cloneSingleton);
    printf("Clone value: %d\n", *cloneInstance);

    SingletonDestroy(destroySingleton, singletonInstance);
    free(cloneInstance);

    return 0;
}