```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

int main() {
    srand(time(NULL));
    int arr[MAX], n;

    printf("Enter the number of elements: ");
    scanf("%d", &n);
    if (n > MAX) {
        printf("Exceeded maximum limit\n");
        return 1;
    }

    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    qsort(arr, n, sizeof(int), compare);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
```