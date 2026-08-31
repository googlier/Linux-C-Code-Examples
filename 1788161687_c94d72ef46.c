#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int num_elements = rand() % 10 + 1;
    int array[num_elements];
    
    for (int i = 0; i < num_elements; i++) {
        array[i] = rand() % 100 + 1;
    }

    printf("Original array: ");
    for (int i = 0; i < num_elements; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    for (int i = 0; i < num_elements - 1; i++) {
        for (int j = 0; j < num_elements - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    for (int i = 0; i < num_elements; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}