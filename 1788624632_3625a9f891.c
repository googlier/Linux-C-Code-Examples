#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

void destroy_array(Array arr) {
    free(arr.data);
}

void fill_array(Array arr) {
    srand(time(NULL));
    for (int i = 0; i < arr.size; i++) {
        arr.data[i] = rand() % 100;
    }
}

int find_max(Array arr) {
    int max = arr.data[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.data[i] > max) {
            max = arr.data[i];
        }
    }
    return max;
}

int main() {
    Array arr = create_array(ARRAY_SIZE);
    fill_array(arr);
    int max = find_max(arr);
    printf("Max element: %d\n", max);
    destroy_array(arr);
    return 0;
}