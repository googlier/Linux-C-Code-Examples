#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton pattern implementation
typedef struct {
    int data;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->array = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->array[i] = rand() % 100;
        }
        instance->data = 0;
    }
    return instance;
}

void setSingletonData(int value) {
    getInstance()->data = value;
}

int getSingletonData() {
    return getInstance()->data;
}

int main() {
    Singleton* singleton = getInstance();
    printf("Initial data: %d\n", getSingletonData());

    // Update data using Singleton pattern
    setSingletonData(42);
    printf("Updated data: %d\n", getSingletonData());

    printf("Array elements:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton->array[i]);
    }
    printf("\n");

    free(singleton->array);
    free(singleton);

    return 0;
}