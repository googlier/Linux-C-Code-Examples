```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int i = low - 1;
        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < arr[high]) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi_final = i + 1;

        quick_sort(arr, low, pi_final - 1);
        quick_sort(arr, pi_final + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % MAX_NUM + 1;
    int arr[n];

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX_NUM;
    }

    quick_sort(arr, 0, n - 1);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}
```