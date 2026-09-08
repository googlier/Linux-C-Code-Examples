#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arr[10], n = sizeof(arr)/sizeof(arr[0]), i, j, min_idx, temp;
    for (i = 0; i < n; i++) arr[i] = rand() % 100;
    for (i = 0; i < n-1; i++) {
        min_idx = i;
        for (j = i+1; j < n; j++)
            if (arr[j] < arr[min_idx]) min_idx = j;
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }
    for (i = 0; i < n; i++) printf("%d ", arr[i]);
    return 0;
}