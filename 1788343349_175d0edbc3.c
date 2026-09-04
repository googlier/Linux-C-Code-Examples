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

void SingletonFreeInstance() {
    free(SingletonGetInstance());
}

int main() {
    srand(time(NULL));
    int* instance1 = SingletonGetInstance();
    int* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works correctly.\n");
    } else {
        printf("Singleton pattern failed.\n");
    }

    SingletonFreeInstance();
    return 0;
}