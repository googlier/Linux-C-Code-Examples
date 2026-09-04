#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void SingletonSetInstance(void* instance) {
    static void* singletonInstance = NULL;
    if (singletonInstance == NULL) {
        singletonInstance = instance;
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    void* instance = SingletonGetInstance();
    if (instance == NULL) {
        SingletonSetInstance((void*)randomValue);
        printf("Singleton Instance Set to: %d\n", randomValue);
    } else {
        printf("Singleton Instance Already Set to: %d\n", *(int*)instance);
    }
    return 0;
}