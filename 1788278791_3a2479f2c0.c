#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMS 100

typedef struct {
    int* nums;
    int count;
} NumSet;

NumSet* createNumSet(int size) {
    NumSet* set = (NumSet*)malloc(sizeof(NumSet));
    set->nums = (int*)malloc(size * sizeof(int));
    set->count = size;
    return set;
}

void fillNumSet(NumSet* set) {
    for (int i = 0; i < set->count; i++) {
        set->nums[i] = rand() % 1000;
    }
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    return (i + 1);
}

void printNumSet(NumSet* set) {
    for (int i = 0; i < set->count; i++) {
        printf("%d ", set->nums[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    NumSet* set = createNumSet(MAX_NUMS);
    fillNumSet(set);
    printf("Original set: ");
    printNumSet(set);
    quickSort(set->nums, 0, set->count - 1);
    printf("Sorted set: ");
    printNumSet(set);
    free(set->nums);
    free(set);
    return 0;
}