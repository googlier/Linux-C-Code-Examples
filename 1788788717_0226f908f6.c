#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* Singleton(void* (*createFunc)(), void* (*getInstanceFunc)()) {
    static void* instance = NULL;
    if (!instance) {
        instance = createFunc();
    }
    return getInstanceFunc(instance);
}

void* Create() {
    int* value = malloc(sizeof(int));
    *value = rand() % MAX;
    return value;
}

void* GetInstance(void* instance) {
    return instance;
}

int main() {
    srand(time(0));

    int* instance1 = (int*)Singleton(Create, GetInstance);
    int* instance2 = (int*)Singleton(Create, GetInstance);

    printf("Instance 1: %d\n", *instance1);
    printf("Instance 2: %d\n", *instance2);

    printf("Are both instances the same? %s\n", (*instance1 == *instance2) ? "Yes" : "No");

    free(instance1);
    free(instance2);

    return 0;
}