#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Element;

void populateArray(Element arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i].value = rand() % 1000;
    }
}

void bubbleSort(Element arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j].value > arr[j + 1].value) {
                Element temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int binarySearch(Element arr[], int size, int target) {
    int left = 0;
    int right = size - 1;
    while(left <= right) {
        int mid = left + (right - left) / 2;
        if(arr[mid].value == target) {
            return mid;
        } else if(arr[mid].value < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Element array[ARRAY_SIZE];
    populateArray(array, ARRAY_SIZE);
    bubbleSort(array, ARRAY_SIZE);
    int target = rand() % 1000;
    int result = binarySearch(array, ARRAY_SIZE, target);
    printf("Target: %d\n", target);
    if(result != -1) {
        printf("Target found at index: %d\n", result);
    } else {
        printf("Target not found\n");
    }
    return 0;
}