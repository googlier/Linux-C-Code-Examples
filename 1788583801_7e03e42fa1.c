#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

int main() {
    srand(time(NULL));

    Element arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i].value = rand() % 100;
        arr[i].index = i;
    }

    bubbleSort(arr, SIZE);

    for (int i = 0; i < SIZE; i++) {
        printf("Value: %d, Index: %d\n", arr[i].value, arr[i].index);
    }

    return 0;
}