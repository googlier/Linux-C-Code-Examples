#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        *(int*)SingletonInstance = rand();
    }
    return SingletonInstance;
}

void SingletonDestroyInstance() {
    if (SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    printf("Instance1: %d\n", *(int*)instance1);
    printf("Instance2: %d\n", *(int*)instance2);
    SingletonDestroyInstance();
    return 0;
}