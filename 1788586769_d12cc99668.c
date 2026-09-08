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

void quicksort(Element arr[], int low, int high) {
    if (low < high) {
        int pivot = arr[high].value;
        int i = (low - 1);
        for (int j = low; j <= high - 1; j++) {
            if (arr[j].value < pivot) {
                i++;
                swap(&arr[i], &arr[j]);
            }
        }
        swap(&arr[i + 1], &arr[high]);
        int pi = i + 1;
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

void findKthSmallest(int arr[], int n, int k) {
    Element elements[n];
    for (int i = 0; i < n; i++) {
        elements[i].value = arr[i];
        elements[i].index = i;
    }
    quicksort(elements, 0, n - 1);
    printf("The %d-th smallest element is %d at index %d\n", k, elements[k - 1].value, elements[k - 1].index);
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 1000;
    }
    int k = rand() % ARRAY_SIZE + 1;
    findKthSmallest(arr, ARRAY_SIZE, k);
    return 0;
}