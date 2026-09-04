#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* Singleton(void* (*constructor)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = constructor();
    }
    return instance;
}

void* getInstance() {
    return Singleton(&createInstance);
}

void* createInstance() {
    int* instance = (int*)malloc(sizeof(int));
    *instance = rand() % 100;
    return instance;
}

void printValue() {
    int* value = (int*)getInstance();
    printf("Value: %d\n", *value);
}

int main() {
    srand(time(0));
    printValue();
    return 0;
}