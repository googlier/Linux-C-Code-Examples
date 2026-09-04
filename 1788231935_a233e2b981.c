#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void* create_array(int size) {
    return malloc(size * sizeof(int));
}

void fill_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void print_array(void* array, int size) {
    int* arr = (int*)array;
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void* filter_array(void* array, int size, int threshold) {
    int* arr = (int*)array;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > threshold) {
            count++;
        }
    }
    void* result = create_array(count);
    int* res = (int*)result;
    int index = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] > threshold) {
            res[index++] = arr[i];
        }
    }
    return result;
}

int main() {
    srand(time(NULL));
    void* array = create_array(ARRAY_SIZE);
    fill_array(array, ARRAY_SIZE);
    print_array(array, ARRAY_SIZE);
    void* filtered_array = filter_array(array, ARRAY_SIZE, 50);
    print_array(filtered_array, ARRAY_SIZE);
    free(array);
    free(filtered_array);
    return 0;
}