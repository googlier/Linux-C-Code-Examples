```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generate_random(int min, int max) {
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

void print_array(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int n = generate_random(5, 20);
    int arr[n];
    for (int i = 0; i < n; i++) {
        arr[i] = generate_random(1, 100);
    }
    printf("Original array: ");
    print_array(arr, n);
    bubble_sort(arr, n);
    printf("Sorted array: ");
    print_array(arr, n);
    return 0;
}
```