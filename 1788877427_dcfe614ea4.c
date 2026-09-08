#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();
    printf("Instance 1: %d\nInstance 2: %d\n", *(int*)instance1, *(int*)instance2);
    if (*(int*)instance1 == *(int*)instance2) {
        printf("Singleton pattern works correctly.\n");
    } else {
        printf("Singleton pattern does not work correctly.\n");
    }
    free(instance1);
    return 0;
}