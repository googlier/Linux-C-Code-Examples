#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        * (void**) instance = SingletonGetInstance();
    }
    return instance;
}

void SingletonDestroyInstance() {
    static void* instance = SingletonGetInstance();
    free(instance);
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    printf("Random Number: %d\n", random_number);
    SingletonDestroyInstance();
    return 0;
}