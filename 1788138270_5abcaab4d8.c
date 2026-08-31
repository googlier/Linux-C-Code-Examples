```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void shuffle(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array array;
    for (int i = 0; i < SIZE; i++) {
        array.data[i] = i + 1;
    }
    printf("Original Array: ");
    printArray(array.data, SIZE);
    shuffle(array.data, SIZE);
    printf("Shuffled Array: ");
    printArray(array.data, SIZE);
    return 0;
}
```