#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int data[ARRAY_SIZE];
    int length;
} Array;

void shuffle(int *array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; --i) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

Array* create_array(int *data, int length) {
    Array *array = (Array*)malloc(sizeof(Array));
    array->length = length;
    for (int i = 0; i < length; ++i) {
        array->data[i] = data[i];
    }
    return array;
}

void print_array(Array *array) {
    for (int i = 0; i < array->length; ++i) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

Array* sort_array(Array *array) {
    Array *sorted_array = create_array(array->data, array->length);
    for (int i = 0; i < sorted_array->length - 1; ++i) {
        for (int j = 0; j < sorted_array->length - i - 1; ++j) {
            if (sorted_array->data[j] > sorted_array->data[j + 1]) {
                int temp = sorted_array->data[j];
                sorted_array->data[j] = sorted_array->data[j + 1];
                sorted_array->data[j + 1] = temp;
            }
        }
    }
    return sorted_array;
}

int main() {
    int data[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; ++i) {
        data[i] = i;
    }
    shuffle(data, ARRAY_SIZE);
    Array *array = create_array(data, ARRAY_SIZE);
    Array *sorted_array = sort_array(array);
    print_array(sorted_array);
    free(array);
    free(sorted_array);
    return 0;
}