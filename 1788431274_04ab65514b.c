#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(int));
        * (int*)instance = rand() % 100;
    }
    return instance;
}

void SingletonFreeInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    int* instance = (int*)SingletonGetInstance();
    printf("Singleton instance value: %d\n", *instance);

    SingletonFreeInstance(instance);

    return 0;
}