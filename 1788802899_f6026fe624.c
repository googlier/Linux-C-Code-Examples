#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance();

typedef struct {
    int* value;
} Singleton;

Singleton* instance = NULL;

void* SingletonGetInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = (int*)malloc(sizeof(int));
        *instance->value = 0;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = (Singleton*)SingletonGetInstance();
    int randomValue = rand() % 100;
    *singleton->value = randomValue;
    printf("Random Value: %d\n", *singleton->value);
    return 0;
}