#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[MAX_SIZE] = {0};
    int n;

    printf("Enter the number of elements (1-%d): ", MAX_SIZE);
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        arr[i] = i + 1;
    }

    shuffle(arr, n);

    printf("Shuffled array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}