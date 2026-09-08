#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*createInstance)(), void (*destroyInstance)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void* CreateInstance() {
    return malloc(sizeof(int));
}

void DestroyInstance(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int* instance = (int*)SingletonGetInstance(CreateInstance, DestroyInstance);
    *instance = rand() % 100;
    printf("Singleton Instance Value: %d\n", *instance);
    DestroyInstance(instance);
    return 0;
}