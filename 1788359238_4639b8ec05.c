#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

Array create_array(int size) {
    Array arr;
    arr.data = (int *)malloc(size * sizeof(int));
    arr.size = size;
    return arr;
}

void fill_array(Array arr, int min, int max) {
    srand(time(NULL));
    for (int i = 0; i < arr.size; i++) {
        arr.data[i] = min + rand() % (max - min + 1);
    }
}

int linear_search(Array arr, int target) {
    for (int i = 0; i < arr.size; i++) {
        if (arr.data[i] == target) {
            return i;
        }
    }
    return -1;
}

void free_array(Array arr) {
    free(arr.data);
}

int main() {
    Array arr = create_array(ARRAY_SIZE);
    fill_array(arr, 1, 1000);

    int target = rand() % 1000 + 1;
    int result = linear_search(arr, target);

    if (result != -1) {
        printf("Element found at index: %d\n", result);
    } else {
        printf("Element not found\n");
    }

    free_array(arr);
    return 0;
}