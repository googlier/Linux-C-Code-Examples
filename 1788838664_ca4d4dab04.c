#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void));
    }
    return instance;
}

void SingletonFreeInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;

    if (num < 50) {
        void* instance1 = SingletonGetInstance();
        void* instance2 = SingletonGetInstance();
        if (instance1 == instance2) {
            printf("Singleton pattern working correctly.\n");
        } else {
            printf("Singleton pattern failed.\n");
        }
        SingletonFreeInstance(instance1);
        SingletonFreeInstance(instance2);
    } else {
        printf("Random number generation successful.\n");
    }

    return 0;
}