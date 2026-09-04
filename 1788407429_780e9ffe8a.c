#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_random_array(int size) {
    int* array = malloc(size * sizeof(int));
    if (array == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void* apply_design_pattern(void* data, int size) {
    int* array = (int*)data;
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
    return array;
}

void print_array(void* data, int size) {
    int* array = (int*)data;
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    void* random_array = create_random_array(ARRAY_SIZE);
    if (random_array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Original Array: ");
    print_array(random_array, ARRAY_SIZE);

    void* sorted_array = apply_design_pattern(random_array, ARRAY_SIZE);
    if (sorted_array == NULL) {
        printf("Sorting failed\n");
        free(random_array);
        return 1;
    }

    printf("Sorted Array: ");
    print_array(sorted_array, ARRAY_SIZE);

    free(sorted_array);
    free(random_array);
    return 0;
}