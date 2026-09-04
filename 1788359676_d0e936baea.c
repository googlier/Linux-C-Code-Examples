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
    free(instance);
}

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    printf("Random Number: %d\n", randomNumber);

    void* singletonInstance = SingletonGetInstance();
    printf("Singleton Instance: %p\n", singletonInstance);

    SingletonDestroyInstance(singletonInstance);

    return 0;
}