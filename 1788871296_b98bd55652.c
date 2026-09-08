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
    free(instance);
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works correctly.\n");
    } else {
        printf("Singleton pattern does not work correctly.\n");
    }

    SingletonDestroyInstance(instance1);
    return 0;
}