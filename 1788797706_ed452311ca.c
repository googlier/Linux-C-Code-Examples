#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int value;
    int* array;
    int length;
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getSingletonInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->value = 0;
        singletonInstance->length = ARRAY_SIZE;
        singletonInstance->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singletonInstance->array[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

int main() {
    Singleton* instance = getSingletonInstance();
    printf("Value: %d\n", instance->value);
    printf("Array: ");
    for (int i = 0; i < instance->length; i++) {
        printf("%d ", instance->array[i]);
    }
    printf("\n");
    free(instance->array);
    free(instance);
    return 0;
}