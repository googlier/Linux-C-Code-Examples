#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    int a[n], b[n], c[n];
    int i, j, k;

    // Initialize arrays
    for (i = 0; i < n; i++) {
        a[i] = rand() % 100;
        b[i] = rand() % 100;
    }

    // Merge arrays using Merge Sort algorithm
    for (i = 0, j = 0, k = 0; i < n && j < n; k++) {
        if (a[i] < b[j]) {
            c[k] = a[i++];
        } else {
            c[k] = b[j++];
        }
    }

    // Copy remaining elements
    while (i < n) {
        c[k++] = a[i++];
    }
    while (j < n) {
        c[k++] = b[j++];
    }

    // Print merged array
    printf("Merged array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", c[i]);
    }

    return 0;
}