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
    int randomNumber = rand() % 100 + 1;

    printf("Random Number: %d\n", randomNumber);

    void* instance = SingletonGetInstance();
    printf("Singleton Instance Address: %p\n", instance);

    SingletonDestroyInstance(instance);

    return 0;
}