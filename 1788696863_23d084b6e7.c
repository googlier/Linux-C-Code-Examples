#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int* data;
    int size;
} List;

void initList(List* list, int size) {
    list->data = (int*)malloc(size * sizeof(int));
    list->size = size;
    for (int i = 0; i < size; i++) {
        list->data[i] = rand() % 100;
    }
}

void printList(List* list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

void freeList(List* list) {
    free(list->data);
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(List* list) {
    for (int i = 0; i < list->size - 1; i++) {
        for (int j = 0; j < list->size - i - 1; j++) {
            if (list->data[j] > list->data[j + 1]) {
                swap(&list->data[j], &list->data[j + 1]);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list, 10);
    printf("Unsorted List: ");
    printList(&list);
    bubbleSort(&list);
    printf("Sorted List: ");
    printList(&list);
    freeList(&list);
    return 0;
}