#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int binary_search(int arr[], int l, int r, int x) {
    while (l <= r) {
        int m = l + (r - l) / 2;
        if (arr[m] == x)
            return m;
        if (arr[m] < x)
            l = m + 1;
        else
            r = m - 1;
    }
    return -1;
}

int main() {
    int arr[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        arr[i] = i + 1;
    }
    shuffle(arr, MAX_NUM);
    printf("Shuffled array: ");
    for (int i = 0; i < MAX_NUM; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    int x = 50;
    int result = binary_search(arr, 0, MAX_NUM - 1, x);
    (result == -1) ? printf("Element is not present in array\n") : printf("Element found at index %d\n", result);
    return 0;
}