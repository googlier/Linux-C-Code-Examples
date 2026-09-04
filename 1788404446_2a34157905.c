#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arr[100], i, n = 100;
    for (i = 0; i < n; i++)
        arr[i] = rand() % 100;
    int max = arr[0];
    for (i = 1; i < n; i++)
        if (arr[i] > max)
            max = arr[i];
    printf("Maximum element is %d\n", max);
    return 0;
}