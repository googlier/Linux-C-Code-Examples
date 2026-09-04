#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} ArrayWrapper;

void initArrayWrapper(ArrayWrapper *wrapper) {
    wrapper->count = 0;
}

void addToArrayWrapper(ArrayWrapper *wrapper, int value) {
    if (wrapper->count < ARRAY_SIZE) {
        wrapper->data[wrapper->count++] = value;
    } else {
        printf("ArrayWrapper is full\n");
    }
}

int getRandomValue() {
    return rand() % 100;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    ArrayWrapper wrapper;
    initArrayWrapper(&wrapper);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int value = getRandomValue();
        addToArrayWrapper(&wrapper, value);
    }

    bubbleSort(wrapper.data, wrapper.count);

    for (int i = 0; i < wrapper.count; i++) {
        printf("%d ", wrapper.data[i]);
    }

    return 0;
}