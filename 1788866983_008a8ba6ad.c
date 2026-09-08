#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int random_number() {
    return rand() % MAX;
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
    int arr[MAX];
    int n = random_number();

    printf("Generating array of size %d\n", n);
    for (int i = 0; i < n; i++) {
        arr[i] = random_number();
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