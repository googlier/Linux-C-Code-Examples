#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void shuffle(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = i + 1;
    }
    shuffle(arr, MAX);
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}