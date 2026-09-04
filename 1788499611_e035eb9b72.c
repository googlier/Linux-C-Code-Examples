#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void initializeArray(int arr[], int size);
void printArray(int arr[], int size);
int findMax(int arr[], int size);
void swap(int *a, int *b);

int main() {
    srand(time(0));
    int array[SIZE];
    initializeArray(array, SIZE);
    printArray(array, SIZE);
    int max = findMax(array, SIZE);
    printf("Max value: %d\n", max);
    return 0;
}

void initializeArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int findMax(int arr[], int size) {
    int max = arr[0];
    for (int i = 1; i < size; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }
    return max;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}