#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonInstance = NULL;

void* SingletonGetInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = malloc(sizeof(void*));
    }
    return singletonInstance;
}

void SingletonDestroyInstance() {
    if (singletonInstance != NULL) {
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int* instance1 = SingletonGetInstance();
    int* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton Pattern is working correctly.\n");
    } else {
        printf("Singleton Pattern is not working correctly.\n");
    }

    SingletonDestroyInstance();

    return 0;
}