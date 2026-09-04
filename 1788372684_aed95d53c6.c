#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    int array[ARRAY_SIZE];
    int *min_element;
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }
    min_element = array;
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (*min_element > array[i]) {
            min_element = array + i;
        }
    }
    printf("Minimum element: %d\n", *min_element);
    return 0;
}