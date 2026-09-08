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

void SingletonDestroyInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    printf("Instance 1: %p\n", instance1);
    printf("Instance 2: %p\n", instance2);

    if (instance1 == instance2) {
        printf("Singleton works correctly.\n");
    } else {
        printf("Singleton does not work correctly.\n");
    }

    SingletonDestroyInstance(instance1);

    void* instance3 = SingletonGetInstance();
    printf("Instance 3: %p\n", instance3);

    if (instance1 == instance3) {
        printf("Singleton works correctly.\n");
    } else {
        printf("Singleton does not work correctly.\n");
    }

    return 0;
}