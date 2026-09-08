#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int size;
    int *elements;
} Array;

Array create_array(int size) {
    Array arr;
    arr.size = size;
    arr.elements = (int *)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr.elements[i] = rand() % 100;
    }
    return arr;
}

void destroy_array(Array arr) {
    free(arr.elements);
}

int find_max(Array arr) {
    int max = arr.elements[0];
    for (int i = 1; i < arr.size; i++) {
        if (arr.elements[i] > max) {
            max = arr.elements[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Array arr = create_array(ARRAY_SIZE);
    int max = find_max(arr);
    printf("Max element: %d\n", max);
    destroy_array(arr);
    return 0;
}