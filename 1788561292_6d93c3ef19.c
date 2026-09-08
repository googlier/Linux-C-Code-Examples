#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* Singleton(void* arg) {
    static int* instance = NULL;
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = Singleton(NULL);
    void* instance2 = Singleton(NULL);

    printf("Instance 1: %d\n", *(int*)instance1);
    printf("Instance 2: %d\n", *(int*)instance2);

    if (instance1 == instance2) {
        printf("Singleton pattern is working.\n");
    } else {
        printf("Singleton pattern is not working.\n");
    }

    free(instance1);
    return 0;
}