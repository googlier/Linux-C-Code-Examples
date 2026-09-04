#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} List;

void initList(List *list) {
    list->size = 0;
}

void addElement(List *list, int value) {
    if (list->size < MAX_SIZE) {
        list->data[list->size++] = value;
    }
}

int getElement(List *list, int index) {
    if (index >= 0 && index < list->size) {
        return list->data[index];
    }
    return -1;
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(List *list) {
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
    List myList;
    initList(&myList);

    for (int i = 0; i < 10; i++) {
        addElement(&myList, rand() % 100);
    }

    printf("Original List: ");
    for (int i = 0; i < myList.size; i++) {
        printf("%d ", getElement(&myList, i));
    }
    printf("\n");

    bubbleSort(&myList);

    printf("Sorted List: ");
    for (int i = 0; i < myList.size; i++) {
        printf("%d ", getElement(&myList, i));
    }
    printf("\n");

    return 0;
}