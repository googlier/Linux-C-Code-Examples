#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    int arr[n];
    int sum = 0;
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
        sum += arr[i];
    }
    printf("Sum of array elements: %d\n", sum);
    return 0;
}