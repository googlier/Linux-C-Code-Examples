#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int *data;
    size_t size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(10 * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance.size = 10;
        srand(time(NULL));
        for (size_t i = 0; i < instance.size; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.value = 0;
    }
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

void printData(Singleton* instance) {
    printf("Data: ");
    for (size_t i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* instance = getInstance();
    printData(instance);
    setValue(instance, 42);
    printf("Value: %d\n", getValue(instance));
    return 0;
}