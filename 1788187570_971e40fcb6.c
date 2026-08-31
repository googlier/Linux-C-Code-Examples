#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        if (SingletonInstance == NULL) {
            exit(1);
        }
        * (int*)SingletonInstance = rand();
    }
    return SingletonInstance;
}

void SingletonDestroy() {
    if (SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    printf("Instance1: %p, Instance2: %p\n", instance1, instance2);
    if (instance1 == instance2) {
        printf("Singleton works correctly\n");
    } else {
        printf("Singleton failed\n");
    }
    SingletonDestroy();
    return 0;
}