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
    srand(time(NULL));
    int* instance = (int*)SingletonGetInstance();
    *instance = rand() % 100;
    printf("Random number: %d\n", *instance);
    SingletonDestroyInstance(instance);
    return 0;
}