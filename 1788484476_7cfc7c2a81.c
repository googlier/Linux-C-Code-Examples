#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void* SingletonGetInstance() {
    static int* instance = NULL;
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    int* instance1 = (int*)SingletonGetInstance();
    int* instance2 = (int*)SingletonGetInstance();

    printf("Instance1: %d\n", *instance1);
    printf("Instance2: %d\n", *instance2);

    if (*instance1 == *instance2) {
        printf("Singleton pattern is working correctly.\n");
    } else {
        printf("Singleton pattern is not working correctly.\n");
    }

    free(instance1);

    return 0;
}