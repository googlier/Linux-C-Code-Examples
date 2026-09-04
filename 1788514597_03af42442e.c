#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int* numbers;
    int size;
} Array;

Array* createArray(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->numbers = (int*)malloc(size * sizeof(int));
    arr->size = size;
    return arr;
}

void fillArray(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->numbers[i] = rand() % MAX_NUM;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->numbers[i]);
    }
    printf("\n");
}

void freeArray(Array* arr) {
    free(arr->numbers);
    free(arr);
}

void* linearSearch(void* arg) {
    Array* arr = (Array*)arg;
    int target = rand() % MAX_NUM;
    printf("Searching for %d\n", target);

    for (int i = 0; i < arr->size; i++) {
        if (arr->numbers[i] == target) {
            printf("Found %d at index %d\n", target, i);
            return (void*)(long)i;
        }
    }

    printf("%d not found\n", target);
    return NULL;
}

int main() {
    Array* arr = createArray(10);
    fillArray(arr);
    printArray(arr);

    pthread_t thread;
    pthread_create(&thread, NULL, linearSearch, arr);
    pthread_join(thread, NULL);

    freeArray(arr);
    return 0;
}