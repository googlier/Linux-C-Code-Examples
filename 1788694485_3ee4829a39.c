#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Design Pattern: Singleton
typedef struct {
    int* array;
    int count;
} ArrayManager;

ArrayManager* getArrayManager() {
    static ArrayManager instance = { NULL, 0 };
    if (instance.array == NULL) {
        instance.array = (int*)malloc(SIZE * sizeof(int));
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.count = SIZE;
    }
    return &instance;
}

// Problem: Sort the array in descending order
void sortArray(ArrayManager* manager) {
    for (int i = 0; i < manager->count - 1; i++) {
        for (int j = i + 1; j < manager->count; j++) {
            if (manager->array[i] < manager->array[j]) {
                int temp = manager->array[i];
                manager->array[i] = manager->array[j];
                manager->array[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    ArrayManager* manager = getArrayManager();
    sortArray(manager);
    for (int i = 0; i < manager->count; i++) {
        printf("%d ", manager->array[i]);
    }
    printf("\n");
    return 0;
}