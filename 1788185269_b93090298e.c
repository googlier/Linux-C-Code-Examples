#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int size = rand() % 10 + 5;
    int *arr = (int *)malloc(size * sizeof(int));
    int i;

    printf("Array of size %d: ", size);
    for (i = 0; i < size; i++) {
        arr[i] = rand() % 100;
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr);
    return 0;
}