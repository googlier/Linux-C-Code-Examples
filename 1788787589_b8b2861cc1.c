#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(NULL));
    int arr[MAX];
    int n = rand() % MAX + 1;

    // Generate random numbers and fill array
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX;
    }

    // Print the array
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}