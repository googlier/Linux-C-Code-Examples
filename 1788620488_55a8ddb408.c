#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int size = rand() % 10 + 1;
    int *array = (int *)malloc(size * sizeof(int));
    int *max_heap = (int *)malloc((size + 1) * sizeof(int));
    int i, j, max_index;

    for (i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    for (i = 0; i < size; i++) {
        max_heap[i + 1] = array[i];
        j = i + 1;
        while (j > 1 && max_heap[j / 2] < max_heap[j]) {
            int temp = max_heap[j / 2];
            max_heap[j / 2] = max_heap[j];
            max_heap[j] = temp;
            j /= 2;
        }
    }

    max_index = size;
    int result = max_heap[1];
    while (max_index > 1) {
        max_heap[1] = max_heap[max_index];
        max_index--;
        j = 1;
        while (2 * j <= max_index) {
            if (2 * j + 1 <= max_index && max_heap[2 * j] < max_heap[2 * j + 1]) {
                if (max_heap[j] < max_heap[2 * j + 1]) {
                    int temp = max_heap[j];
                    max_heap[j] = max_heap[2 * j + 1];
                    max_heap[2 * j + 1] = temp;
                    j = 2 * j + 1;
                } else {
                    break;
                }
            } else {
                if (max_heap[j] < max_heap[2 * j]) {
                    int temp = max_heap[j];
                    max_heap[j] = max_heap[2 * j];
                    max_heap[2 * j] = temp;
                    j = 2 * j;
                } else {
                    break;
                }
            }
        }
    }

    printf("Random array: ");
    for (i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Max element in the array using heap sort: %d\n", result);

    free(array);
    free(max_heap);

    return 0;
}