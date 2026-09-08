#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generate_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

void bubble_sort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    int n = generate_random_number(5, 20);
    int arr[MAX_NUM];

    printf("Generated array of size %d:\n", n);
    for (int i = 0; i < n; i++) {
        arr[i] = generate_random_number(1, 100);
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubble_sort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}