#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int linearSearch(int arr[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int x = rand() % 100;
    int result = linearSearch(arr, ARRAY_SIZE, x);

    if (result == -1) {
        printf("Element is not present in array\n");
    } else {
        printf("Element found at index %d\n", result);
    }

    return 0;
}