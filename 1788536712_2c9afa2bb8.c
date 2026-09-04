#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*) instance = rand();
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    printf("Instance1: %p, Instance2: %p\n", instance1, instance2);
    if (instance1 == instance2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }
    free(instance1);
    return 0;
}