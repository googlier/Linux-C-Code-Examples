#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonCreate(void (*init_func)(void*), void* arg) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
        (*init_func)(instance);
    }
    return instance;
}

void SingletonDestroy(void* instance) {
    free(instance);
}

void SingletonInit(void* instance) {
    *(int*)instance = rand() % MAX_NUM;
}

int SingletonGetValue(void* instance) {
    return *(int*)instance;
}

int main() {
    srand(time(NULL));

    int* singletonInstance = (int*)SingletonCreate(SingletonInit, NULL);
    int value = SingletonGetValue(singletonInstance);

    printf("Singleton value: %d\n", value);

    SingletonDestroy(singletonInstance);

    return 0;
}