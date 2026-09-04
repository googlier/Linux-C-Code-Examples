#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int find_max(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    int size = rand() % (MAX - 10) + 10;
    int arr[MAX];

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }

    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int max = find_max(arr, size);
    printf("Maximum: %d\n", max);

    return 0;
}