#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* int_array = (int*)array;
    for (int i = 0; i < size; i++) {
        int_array[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* int_array = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", int_array[i]);
    }
    printf("\n");
}

void* clone_array(void* original, int size) {
    void* clone = create_array(size);
    int* original_array = (int*)original;
    int* clone_array = (int*)clone;
    for (int i = 0; i < size; i++) {
        clone_array[i] = original_array[i];
    }
    return clone;
}

int main() {
    srand(time(NULL));
    void* original_array = create_array(ARRAY_SIZE);
    fill_array(original_array, ARRAY_SIZE);
    printf("Original Array: ");
    print_array(original_array, ARRAY_SIZE);

    void* cloned_array = clone_array(original_array, ARRAY_SIZE);
    printf("Cloned Array: ");
    print_array(cloned_array, ARRAY_SIZE);

    free(original_array);
    free(cloned_array);
    return 0;
}