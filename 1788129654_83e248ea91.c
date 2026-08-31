```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int *array;
    int size;
} RandomArray;

RandomArray createRandomArray(int size) {
    RandomArray ra;
    ra.size = size;
    ra.array = (int *)malloc(size * sizeof(int));
    srand(time(0));
    for (int i = 0; i < size; i++) {
        ra.array[i] = rand() % MAX;
    }
    return ra;
}

void printArray(RandomArray ra) {
    for (int i = 0; i < ra.size; i++) {
        printf("%d ", ra.array[i]);
    }
    printf("\n");
}

void destroyRandomArray(RandomArray ra) {
    free(ra.array);
}

RandomArray mergeSort(RandomArray ra) {
    if (ra.size <= 1) {
        return ra;
    }
    int mid = ra.size / 2;
    RandomArray left, right;
    left.size = mid;
    left.array = ra.array;
    right.size = ra.size - mid;
    right.array = ra.array + mid;

    left = mergeSort(left);
    right = mergeSort(right);

    int *result = (int *)malloc(ra.size * sizeof(int));
    int i = 0, j = 0, k = 0;

    while (i < left.size && j < right.size) {
        if (left.array[i] < right.array[j]) {
            result[k++] = left.array[i++];
        } else {
            result[k++] = right.array[j++];
        }
    }

    while (i < left.size) {
        result[k++] = left.array[i++];
    }

    while (j < right.size) {
        result[k++] = right.array[j++];
    }

    free(left.array);
    free(right.array);

    RandomArray merged;
    merged.size = ra.size;
    merged.array = result;
    return merged;
}

int main() {
    int size = 10;
    RandomArray ra = createRandomArray(size);
    printf("Original Array: ");
    printArray(ra);

    RandomArray sorted = mergeSort(ra);
    printf("Sorted Array: ");
    printArray(sorted);

    destroyRandomArray(sorted);

    return 0;
}
```