#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(type) ((type*)GetSingletonInstance(sizeof(type)))

static void* GetSingletonInstance(size_t size) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(size);
        atexit(free);
    }
    return instance;
}

typedef struct {
    int value;
} Singleton;

Singleton* CreateSingleton(int value) {
    Singleton* instance = GET_SINGLETON_INSTANCE(Singleton);
    instance->value = value;
    return instance;
}

int GetSingletonValue() {
    Singleton* instance = GET_SINGLETON_INSTANCE(Singleton);
    return instance->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    CreateSingleton(randomValue);
    printf("Singleton Value: %d\n", GetSingletonValue());
    return 0;
}