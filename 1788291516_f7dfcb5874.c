#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    int max_element = arr[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (arr[i] > max_element) {
            max_element = arr[i];
        }
    }

    printf("Maximum element in the array: %d\n", max_element);

    return 0;
}