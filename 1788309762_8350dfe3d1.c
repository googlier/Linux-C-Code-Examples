#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} RandomArray;

RandomArray* create_random_array() {
    RandomArray* arr = (RandomArray*)malloc(sizeof(RandomArray));
    arr->size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = rand() % 1000;
    }
    return arr;
}

void print_array(RandomArray* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int find_max(RandomArray* arr) {
    int max = arr->data[0];
    for (int i = 1; i < arr->size; i++) {
        if (arr->data[i] > max) {
            max = arr->data[i];
        }
    }
    return max;
}

int main() {
    RandomArray* arr = create_random_array();
    print_array(arr);
    int max_value = find_max(arr);
    printf("Max value: %d\n", max_value);
    free(arr);
    return 0;
}