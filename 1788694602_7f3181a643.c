#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    int arr[size];
    int sum = 0;

    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
        sum += arr[i];
    }

    printf("Array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nSum: %d\n", sum);

    return 0;
}