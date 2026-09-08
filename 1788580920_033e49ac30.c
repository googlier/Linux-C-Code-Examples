#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} List;

void initList(List *list) {
    list->size = 0;
}

void addElement(List *list, int value) {
    if (list->size < MAX) {
        list->data[list->size++] = value;
    }
}

int getElement(List *list, int index) {
    if (index >= 0 && index < list->size) {
        return list->data[index];
    }
    return -1;
}

void deleteElement(List *list, int index) {
    if (index >= 0 && index < list->size) {
        for (int i = index; i < list->size - 1; i++) {
            list->data[i] = list->data[i + 1];
        }
        list->size--;
    }
}

void printList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

int main() {
    List myList;
    initList(&myList);

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        addElement(&myList, rand() % 100);
    }

    printf("Original list: ");
    printList(&myList);

    deleteElement(&myList, 5);

    printf("List after deleting element at index 5: ");
    printList(&myList);

    return 0;
}