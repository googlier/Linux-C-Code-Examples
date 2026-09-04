#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} DataHolder;

void populateArray(DataHolder *dh) {
    for (int i = 0; i < dh->size; i++) {
        dh->data[i] = rand() % 100;
    }
}

void printArray(DataHolder *dh) {
    for (int i = 0; i < dh->size; i++) {
        printf("%d ", dh->data[i]);
    }
    printf("\n");
}

int binarySearch(DataHolder *dh, int target) {
    int left = 0, right = dh->size - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (dh->data[mid] == target) {
            return mid;
        } else if (dh->data[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    DataHolder dh;
    dh.size = ARRAY_SIZE;
    populateArray(&dh);
    printf("Array: ");
    printArray(&dh);

    int target = rand() % 100;
    printf("Target: %d\n", target);

    int result = binarySearch(&dh, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}