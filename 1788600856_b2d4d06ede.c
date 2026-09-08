#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void SingletonDeleteInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int randomPattern = rand() % 2;

    if (randomPattern == 0) {
        void* instance1 = SingletonGetInstance();
        void* instance2 = SingletonGetInstance();
        if (instance1 == instance2) {
            printf("Singleton pattern works correctly.\n");
        } else {
            printf("Singleton pattern failed.\n");
        }
        SingletonDeleteInstance(instance1);
    } else {
        printf("Random pattern not implemented.\n");
    }

    return 0;
}