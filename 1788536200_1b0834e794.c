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
    int randomNumber = rand() % 100;
    void* singletonInstance = SingletonGetInstance();

    if (singletonInstance != NULL) {
        printf("Singleton instance created with random number: %d\n", randomNumber);
        SingletonDeleteInstance(singletonInstance);
    }

    return 0;
}