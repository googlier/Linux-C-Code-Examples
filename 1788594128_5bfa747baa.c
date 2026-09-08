#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int numbers[MAX_NUM];
    int size;
} RandomArray;

RandomArray* generate_random_array(int size) {
    RandomArray* array = (RandomArray*)malloc(sizeof(RandomArray));
    array->size = size;
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        array->numbers[i] = rand() % 100;
    }
    return array;
}

void print_array(RandomArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->numbers[i]);
    }
    printf("\n");
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int partition(RandomArray* array, int low, int high) {
    int pivot = array->numbers[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (array->numbers[j] < pivot) {
            i++;
            swap(&array->numbers[i], &array->numbers[j]);
        }
    }
    swap(&array->numbers[i + 1], &array->numbers[high]);
    return i + 1;
}

void quick_sort(RandomArray* array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quick_sort(array, low, pi - 1);
        quick_sort(array, pi + 1, high);
    }
}

int main() {
    int size = 10;
    RandomArray* array = generate_random_array(size);
    print_array(array);
    quick_sort(array, 0, size - 1);
    print_array(array);
    free(array);
    return 0;
}