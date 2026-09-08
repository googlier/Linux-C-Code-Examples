#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100000

typedef struct {
    int data;
} Item;

void insertSort(Item arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i].data;
        int j = i - 1;
        while (j >= 0 && arr[j].data > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1].data = key;
    }
}

int main() {
    srand(time(0));
    Item arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i].data = rand() % 1000000;
    }

    insertSort(arr, ARRAY_SIZE);

    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i].data);
    }
    printf("\n");

    return 0;
}