#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* create_array(int size) {
    int* array = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void* clone_array(void* array, int size) {
    int* new_array = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        new_array[i] = ((int*)array)[i];
    }
    return new_array;
}

int main() {
    srand(time(NULL));

    int* original_array = create_array(ARRAY_SIZE);
    printf("Original Array: ");
    print_array(original_array, ARRAY_SIZE);

    void* cloned_array = clone_array(original_array, ARRAY_SIZE);
    printf("Cloned Array: ");
    print_array(cloned_array, ARRAY_SIZE);

    free(original_array);
    free(cloned_array);

    return 0;
}