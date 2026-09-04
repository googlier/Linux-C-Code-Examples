#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {NULL, 0};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.data == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
    }
    return &instance;
}

int getElement(int index) {
    Singleton *instance = getInstance();
    if (index < 0 || index >= instance->size) {
        printf("Invalid index\n");
        return -1;
    }
    return instance->data[index];
}

int main() {
    printf("Element at index 3: %d\n", getElement(3));
    printf("Element at index 7: %d\n", getElement(7));
    return 0;
}