#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* generate_random_array(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void print_array(int* array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = generate_random_array(ARRAY_SIZE);
    printf("Original Array:\n");
    print_array(array, ARRAY_SIZE);

    int target = 50;
    int count = 0;
    for(int i = 0; i < ARRAY_SIZE; i++) {
        if(array[i] >= target) {
            count++;
        }
    }

    printf("Numbers greater than or equal to %d: %d\n", target, count);

    free(array);
    return 0;
}