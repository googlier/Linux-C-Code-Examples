#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

void* create_array(int size, int (*create_element)(int)) {
    void* arr = malloc(size * sizeof(int));
    if (arr == NULL) {
        return NULL;
    }
    for (int i = 0; i < size; i++) {
        ((int*)arr)[i] = create_element(i);
    }
    return arr;
}

int generate_random_number(int index) {
    return rand() % 100;
}

void print_array(void* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", ((int*)arr)[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int* array = (int*)create_array(SIZE, generate_random_number);
    if (array == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    print_array(array, SIZE);
    free(array);
    return 0;
}