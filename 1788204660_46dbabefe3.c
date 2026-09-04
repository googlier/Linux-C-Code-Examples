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

void displayList(List *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    List myList;
    initList(&myList);

    for (int i = 0; i < 10; i++) {
        addElement(&myList, rand() % 100);
    }

    printf("Original List: ");
    displayList(&myList);

    int index = rand() % myList.size;
    int value = getElement(&myList, index);
    printf("Element at index %d: %d\n", index, value);

    return 0;
}