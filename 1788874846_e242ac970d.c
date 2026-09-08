#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*)instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    int* instance1 = (int*)SingletonGetInstance();
    int* instance2 = (int*)SingletonGetInstance();

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    if (instance1 == instance2) {
        printf("Singleton works\n");
    } else {
        printf("Singleton failed\n");
    }

    free(instance1);

    return 0;
}