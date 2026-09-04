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

void SingletonFreeInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    if (instance1 == instance2) {
        printf("Singleton works correctly.\n");
    } else {
        printf("Singleton does not work correctly.\n");
    }
    SingletonFreeInstance(instance1);
    return 0;
}