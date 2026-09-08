#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

typedef struct {
    int key;
} Node;

typedef struct {
    Node* nodes;
    int count;
} Heap;

void swap(Node* a, Node* b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(Heap* heap, int index) {
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap->count && heap->nodes[left].key > heap->nodes[largest].key)
        largest = left;

    if (right < heap->count && heap->nodes[right].key > heap->nodes[largest].key)
        largest = right;

    if (largest != index) {
        swap(&heap->nodes[index], &heap->nodes[largest]);
        heapify(heap, largest);
    }
}

void buildHeap(Heap* heap) {
    for (int i = heap->count / 2 - 1; i >= 0; i--)
        heapify(heap, i);
}

int extractMax(Heap* heap) {
    int max = heap->nodes[0].key;
    heap->nodes[0] = heap->nodes[--heap->count];
    heapify(heap, 0);
    return max;
}

void heapSort(int* arr, int size) {
    Heap heap;
    heap.nodes = (Node*)malloc(size * sizeof(Node));
    heap.count = size;

    for (int i = 0; i < size; i++) {
        heap.nodes[i].key = arr[i];
    }

    buildHeap(&heap);

    for (int i = size - 1; i > 0; i--) {
        swap(&heap.nodes[0], &heap.nodes[i]);
        heap.count--;
        heapify(&heap, 0);
    }

    free(heap.nodes);
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100000;
    }

    heapSort(arr, ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}