#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generate_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void bubble_sort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = generate_random_number(5, 15);
    int arr[MAX];
    
    printf("Randomly generated array of size %d: ", n);
    for (int i = 0; i < n; i++) {
        arr[i] = generate_random_number(1, 100);
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubble_sort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}