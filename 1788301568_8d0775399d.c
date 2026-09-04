#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

Item* createItem(int value) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->value = value;
    return item;
}

void freeItem(Item* item) {
    free(item);
}

void swap(Item* a, Item* b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Item* arr, int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].value > arr[j+1].value) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = 10;
    Item* arr = (Item*)malloc(n * sizeof(Item));
    for (int i = 0; i < n; i++) {
        arr[i] = *createItem(rand() % 100);
    }

    bubbleSort(arr, n);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        freeItem(&arr[i]);
    }
    free(arr);

    return 0;
}