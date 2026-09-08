#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

void* MallocSafe(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

int Compare(const void* a, const void* b) {
    return (*(int*)a - *(int*)b);
}

void* QuickSort(void* arr, int left, int right) {
    int pivot = *(int*)((int*)arr + right);
    int i = left - 1;
    for (int j = left; j < right; j++) {
        if (*(int*)((int*)arr + j) < pivot) {
            i++;
            int temp = *(int*)((int*)arr + i);
            *(int*)((int*)arr + i) = *(int*)((int*)arr + j);
            *(int*)((int*)arr + j) = temp;
        }
    }
    int temp = *(int*)((int*)arr + i + 1);
    *(int*)((int*)arr + i + 1) = *(int*)((int*)arr + right);
    *(int*)((int*)arr + right) = temp;
    return (void*)((int*)arr + i + 1);
}

int main() {
    srand(time(NULL));
    int* array = MallocSafe(sizeof(int) * ARRAY_SIZE);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 10000;
    }

    qsort(array, ARRAY_SIZE, sizeof(int), Compare);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    free(array);
    return 0;
}