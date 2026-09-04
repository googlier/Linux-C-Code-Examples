#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* Singleton_GetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        *((int*)instance) = rand() % SIZE;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = Singleton_GetInstance();
    void* instance2 = Singleton_GetInstance();
    printf("Instance 1: %d\n", *((int*)instance1));
    printf("Instance 2: %d\n", *((int*)instance2));
    if (instance1 == instance2) {
        printf("Singleton pattern works correctly.\n");
    } else {
        printf("Singleton pattern does not work correctly.\n");
    }
    free(instance1);
    return 0;
}