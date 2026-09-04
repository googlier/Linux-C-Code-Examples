#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} List;

void initList(List *list) {
    list->size = 0;
}

void addElement(List *list, int element) {
    if (list->size < MAX_SIZE) {
        list->data[list->size++] = element;
    }
}

int getElement(List *list, int index) {
    if (index >= 0 && index < list->size) {
        return list->data[index];
    }
    return -1;
}

int removeElement(List *list, int index) {
    if (index >= 0 && index < list->size) {
        int removed = list->data[index];
        for (int i = index; i < list->size - 1; i++) {
            list->data[i] = list->data[i + 1];
        }
        list->size--;
        return removed;
    }
    return -1;
}

void printList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        addElement(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    removeElement(&list, rand() % list.size);

    printf("Updated List: ");
    printList(&list);

    return 0;
}