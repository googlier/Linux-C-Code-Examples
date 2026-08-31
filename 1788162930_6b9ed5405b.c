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

int main() {
    srand(time(NULL));
    int* instance1 = (int*)SingletonGetInstance();
    int* instance2 = (int*)SingletonGetInstance();

    *instance1 = rand();
    *instance2 = rand();

    printf("Instance1: %d\n", *instance1);
    printf("Instance2: %d\n", *instance2);

    return 0;
}