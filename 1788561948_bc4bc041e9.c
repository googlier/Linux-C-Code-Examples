#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern

typedef struct {
    int value;
    int* data;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = 0;
        instance.data = (int*)malloc(size * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(NULL));
    int size = rand() % 100 + 1;

    Singleton* singletonInstance = getInstance(size);
    for (int i = 0; i < size; i++) {
        singletonInstance->data[i] = rand() % 100;
    }

    printf("Singleton instance value: %d\n", singletonInstance->value);
    printf("Data array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", singletonInstance->data[i]);
    }
    printf("\n");

    free(singletonInstance->data);

    return 0;
}