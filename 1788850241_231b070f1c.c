#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
    srand(time(0));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int max = find_max(arr, SIZE);
    printf("Maximum element: %d\n", max);

    return 0;
}