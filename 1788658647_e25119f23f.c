#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void* (*createInstance)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void* CreateInstance() {
    return malloc(sizeof(int));
}

int main() {
    srand(time(NULL));
    int* instance = (int*)SingletonGetInstance(&CreateInstance);
    *instance = rand() % 100;
    printf("Random number: %d\n", *instance);
    free(instance);
    return 0;
}