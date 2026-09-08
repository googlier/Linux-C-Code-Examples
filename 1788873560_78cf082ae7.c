#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    for (int i = 0; i < size; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array arr) {
    free(arr.data);
}

void bubble_sort(Array *arr) {
    int n = arr->size;
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr->data[j] > arr->data[j+1]) {
                int temp = arr->data[j];
                arr->data[j] = arr->data[j+1];
                arr->data[j+1] = temp;
            }
        }
    }
}

int binary_search(Array *arr, int target) {
    int low = 0, high = arr->size - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr->data[mid] == target) {
            return mid;
        } else if (arr->data[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr = create_array(10);
    bubble_sort(&arr);
    int target = arr.data[rand() % arr.size];
    int index = binary_search(&arr, target);
    printf("Array: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\nTarget: %d\n", target);
    if (index != -1) {
        printf("Found at index: %d\n", index);
    } else {
        printf("Not found\n");
    }
    destroy_array(arr);
    return 0;
}