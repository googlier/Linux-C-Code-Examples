#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* Singleton(void* (*creator)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = creator();
    }
    return instance;
}

void* Factory(void* (*creator)(), int type) {
    switch (type) {
        case 0:
            return creator();
        default:
            return NULL;
    }
}

void* Creator() {
    int* ptr = (int*)malloc(sizeof(int));
    *ptr = rand() % 100;
    return ptr;
}

int main() {
    srand(time(NULL));

    int* singleton = (int*)Singleton(Creator);
    int* factory = (int*)Factory(Creator, rand() % 2);

    printf("Singleton Value: %d\n", *singleton);
    printf("Factory Value: %d\n", *factory);

    free(singleton);
    free(factory);

    return 0;
}