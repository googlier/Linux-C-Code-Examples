#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Heap;

void heapify(Heap *heap, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->size && heap->data[left] > heap->data[largest]) {
        largest = left;
    }

    if (right < heap->size && heap->data[right] > heap->data[largest]) {
        largest = right;
    }

    if (largest != index) {
        int temp = heap->data[index];
        heap->data[index] = heap->data[largest];
        heap->data[largest] = temp;
        heapify(heap, largest);
    }
}

void buildHeap(Heap *heap) {
    for (int i = heap->size / 2 - 1; i >= 0; i--) {
        heapify(heap, i);
    }
}

void heapSort(Heap *heap) {
    buildHeap(heap);
    for (int i = heap->size - 1; i > 0; i--) {
        int temp = heap->data[0];
        heap->data[0] = heap->data[i];
        heap->data[i] = temp;
        heap->size--;
        heapify(heap, 0);
    }
}

int main() {
    srand(time(0));
    Heap heap;
    heap.size = 10;
    for (int i = 0; i < heap.size; i++) {
        heap.data[i] = rand() % 100;
    }

    printf("Original array: ");
    for (int i = 0; i < heap.size; i++) {
        printf("%d ", heap.data[i]);
    }
    printf("\n");

    heapSort(&heap);

    printf("Sorted array: ");
    for (int i = 0; i < heap.size; i++) {
        printf("%d ", heap.data[i]);
    }
    printf("\n");

    return 0;
}