#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    int index;
} Element;

void swap(Element *a, Element *b) {
    Element temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Element arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].value > arr[j+1].value) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

void printArray(Element arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Element arr[ARRAY_SIZE];
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].value = rand() % 1000;
        arr[i].index = i;
    }
    
    bubbleSort(arr, ARRAY_SIZE);
    
    printf("Sorted array by value:\n");
    printArray(arr, ARRAY_SIZE);
    
    return 0;
}