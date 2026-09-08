#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(SIZE);
    }
    return instance;
}

void FreeSingletonInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

void* FactoryCreateInstance(int type) {
    if (type == 1) {
        return SingletonGetInstance();
    } else {
        return malloc(SIZE);
    }
}

void FactoryDestroyInstance(void* instance, int type) {
    if (type == 1) {
        FreeSingletonInstance(instance);
    } else {
        free(instance);
    }
}

int main() {
    srand(time(NULL));
    int randomType = rand() % 2 + 1;
    void* instance = FactoryCreateInstance(randomType);
    printf("Instance created with type: %d\n", randomType);
    FactoryDestroyInstance(instance, randomType);
    printf("Instance destroyed\n");
    return 0;
}