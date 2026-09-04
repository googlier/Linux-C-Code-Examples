#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

typedef struct {
    int value;
} Box;

void swap(Box *a, Box *b) {
    Box temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Box arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].value > arr[j+1].value)
                swap(&arr[j], &arr[j+1]);
        }
    }
}

int main() {
    srand(time(NULL));
    int n = 10;
    Box boxes[n];

    for (int i = 0; i < n; i++) {
        boxes[i].value = rand() % MAX_VALUE;
    }

    bubbleSort(boxes, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", boxes[i].value);
    }

    return 0;
}