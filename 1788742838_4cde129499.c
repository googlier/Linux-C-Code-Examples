#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int array[SIZE];
    int *ptr = array;
    for (int i = 0; i < SIZE; i++) {
        *(ptr + i) = rand() % 100;
    }
    printf("Original Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", *(ptr + i));
    }
    printf("\n");
    for (int i = 0; i < SIZE / 2; i++) {
        int temp = *(ptr + i);
        *(ptr + i) = *(ptr + SIZE - i - 1);
        *(ptr + SIZE - i - 1) = temp;
    }
    printf("Reversed Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", *(ptr + i));
    }
    printf("\n");
    return 0;
}