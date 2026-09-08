#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int value;
    int *array;
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = initialValue;
        instance.array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.array == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(NULL));

    int initialValue = rand() % 100;
    Singleton* singletonInstance = getInstance(initialValue);

    printf("Singleton Value: %d\n", singletonInstance->value);
    printf("Array Values: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singletonInstance->array[i]);
    }
    printf("\n");

    free(singletonInstance->array);

    return 0;
}