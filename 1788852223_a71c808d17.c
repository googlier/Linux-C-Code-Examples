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

void SingletonDestroyInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    void* instance = SingletonGetInstance();
    if (instance == NULL) {
        printf("Singleton instance not created\n");
        return 1;
    }

    printf("Random number: %d\n", randomNumber);

    SingletonDestroyInstance(instance);

    return 0;
}