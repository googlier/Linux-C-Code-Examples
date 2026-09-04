#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonInstance = NULL;

void* SingletonGetInstance() {
    if (SingletonInstance == NULL) {
        SingletonInstance = malloc(sizeof(void*));
    }
    return SingletonInstance;
}

void SingletonSetInstance(void* instance) {
    SingletonInstance = instance;
}

void SingletonDestroyInstance() {
    if (SingletonInstance != NULL) {
        free(SingletonInstance);
        SingletonInstance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    printf("Random Number: %d\n", random_number);
    return 0;
}