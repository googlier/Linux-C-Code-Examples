#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int main() {
    srand(time(0));
    int arr[MAX], n = 10, i, j, temp;

    // Generate random numbers and store them in an array
    for (i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    // Shuffle the array
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }

    // Print the shuffled array
    printf("Shuffled Array:\n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}