#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int arr[SIZE], max, min;
    
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
        if (i == 0) {
            max = min = arr[i];
        } else {
            if (arr[i] > max) {
                max = arr[i];
            } else if (arr[i] < min) {
                min = arr[i];
            }
        }
    }
    
    printf("Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\nMax: %d\nMin: %d\n", max, min);
    
    return 0;
}