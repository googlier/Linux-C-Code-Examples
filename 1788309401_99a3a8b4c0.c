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

    printf("Instance 1: %d\n", *(int*)instance1);
    printf("Instance 2: %d\n", *(int*)instance2);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Instances are different\n");
    }

    free(instance1);
    return 0;
}