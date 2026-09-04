#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int* generate_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void selection_sort(int* array, int size) {
    for(int i = 0; i < size - 1; i++) {
        int min_index = i;
        for(int j = i + 1; j < size; j++) {
            if(array[j] < array[min_index]) {
                min_index = j;
            }
        }
        int temp = array[min_index];
        array[min_index] = array[i];
        array[i] = temp;
    }
}

void print_array(int* array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;
    int* array = generate_random_array(size);
    printf("Original array:\n");
    print_array(array, size);
    selection_sort(array, size);
    printf("Sorted array:\n");
    print_array(array, size);
    free(array);
    return 0;
}