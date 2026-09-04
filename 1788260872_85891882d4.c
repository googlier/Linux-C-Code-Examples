#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* GetSingletonInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(int));
        if (SingletonInstance == NULL) {
            return NULL;
        }
        * (int*)SingletonInstance = rand() % 100;
    }
    return SingletonInstance;
}

int main() {
    srand(time(NULL));
    void* instance1 = GetSingletonInstance();
    void* instance2 = GetSingletonInstance();
    if (instance1 == instance2) {
        printf("Singleton pattern works: Both instances are the same\n");
    } else {
        printf("Singleton pattern failed: Instances are different\n");
    }
    if (instance1 != NULL) {
        free(instance1);
    }
    return 0;
}