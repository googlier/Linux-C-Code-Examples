#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} List;

void initializeList(List *list) {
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

int findElement(List *list, int element) {
    for (int i = 0; i < list->size; i++) {
        if (list->data[i] == element) {
            return i;
        }
    }
    return -1;
}

void removeElement(List *list, int element) {
    int index = findElement(list, element);
    if (index != -1) {
        for (int i = index; i < list->size - 1; i++) {
            list->data[i] = list->data[i + 1];
        }
        list->size--;
    }
}

int main() {
    srand(time(NULL));
    List list;
    initializeList(&list);

    for (int i = 0; i < 20; i++) {
        addElement(&list, rand() % 100);
    }

    printf("List elements: ");
    for (int i = 0; i < list.size; i++) {
        printf("%d ", getElement(&list, i));
    }
    printf("\n");

    int searchElement = rand() % 100;
    int index = findElement(&list, searchElement);
    if (index != -1) {
        printf("Element %d found at index %d\n", searchElement, index);
    } else {
        printf("Element %d not found\n", searchElement);
    }

    removeElement(&list, searchElement);
    printf("After removing element %d: ", searchElement);
    for (int i = 0; i < list.size; i++) {
        printf("%d ", getElement(&list, i));
    }
    printf("\n");

    return 0;
}