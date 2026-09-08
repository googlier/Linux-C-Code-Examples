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

void SingletonFreeInstance(void) {
    void* instance = SingletonGetInstance();
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;

    void* instance = SingletonGetInstance();
    printf("Random Number: %d\n", randomNumber);

    SingletonFreeInstance();

    return 0;
}