#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        *instance = malloc(sizeof(int));
        **(int**)instance = rand() % MAX_NUM;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    printf("Instance 1 Value: %d\n", **(int**)instance1);
    printf("Instance 2 Value: %d\n", **(int**)instance2);

    if (**(int**)instance1 == **(int**)instance2) {
        printf("Singleton works correctly.\n");
    } else {
        printf("Singleton does not work correctly.\n");
    }

    free(**(int**)instance1);
    free(instance1);
    free(instance2);

    return 0;
}