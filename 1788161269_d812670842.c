#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton(void* (*constructor)(), void* (*destructor)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = constructor();
    }
    return instance;
}

void destroyInstance(void* instance, void (*destructor)()) {
    if (instance != NULL) {
        destructor(instance);
        instance = NULL;
    }
}

void* Constructor() {
    static int* data = NULL;
    if (data == NULL) {
        data = (int*)malloc(sizeof(int));
        *data = rand() % 100;
    }
    return data;
}

void Destructor(void* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));
    int* singletonData = (int*)Singleton(Constructor, Destructor);
    printf("Singleton Data: %d\n", *singletonData);
    destroyInstance(singletonData, Destructor);
    return 0;
}