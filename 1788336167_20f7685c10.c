#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
typedef struct {
    int *array;
    int size;
} ArrayManager;

ArrayManager *arrayManagerInstance = NULL;

ArrayManager* ArrayManagerGetInstance() {
    if (arrayManagerInstance == NULL) {
        arrayManagerInstance = (ArrayManager*)malloc(sizeof(ArrayManager));
        arrayManagerInstance->array = (int*)malloc(SIZE * sizeof(int));
        arrayManagerInstance->size = SIZE;
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            arrayManagerInstance->array[i] = rand() % 100;
        }
    }
    return arrayManagerInstance;
}

void PrintArray() {
    ArrayManager *manager = ArrayManagerGetInstance();
    printf("Array: ");
    for (int i = 0; i < manager->size; i++) {
        printf("%d ", manager->array[i]);
    }
    printf("\n");
}

void FreeArrayManager() {
    ArrayManager *manager = ArrayManagerGetInstance();
    free(manager->array);
    free(manager);
    arrayManagerInstance = NULL;
}

int main() {
    PrintArray();
    FreeArrayManager();
    return 0;
}