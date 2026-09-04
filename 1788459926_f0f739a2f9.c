#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* createArray(int n) {
    int* arr = (int*)malloc(n * sizeof(int));
    for(int i = 0; i < n; i++) {
        arr[i] = rand() % MAX;
    }
    return arr;
}

void printArray(void* arr, int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", ((int*)arr)[i]);
    }
    printf("\n");
}

void bubbleSort(void* arr, int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(((int*)arr)[j] > ((int*)arr)[j+1]) {
                int temp = ((int*)arr)[j];
                ((int*)arr)[j] = ((int*)arr)[j+1];
                ((int*)arr)[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    void* arr = createArray(n);
    printArray(arr, n);
    bubbleSort(arr, n);
    printf("Sorted array: ");
    printArray(arr, n);
    free(arr);
    return 0;
}