#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Node;

typedef struct {
    Node nodes[ARRAY_SIZE];
    int size;
} LinkedList;

void init(LinkedList *list) {
    list->size = 0;
}

int isEmpty(LinkedList *list) {
    return list->size == 0;
}

void append(LinkedList *list, int value) {
    if (list->size < ARRAY_SIZE) {
        list->nodes[list->size].data = value;
        list->size++;
    }
}

int removeLast(LinkedList *list) {
    if (!isEmpty(list)) {
        int value = list->nodes[list->size - 1].data;
        list->size--;
        return value;
    }
    return -1;
}

void display(LinkedList *list) {
    for (int i = 0; i < list->size; i++) {
        printf("%d ", list->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        int value = rand() % 100;
        append(&list, value);
    }

    printf("Original List: ");
    display(&list);

    for (int i = 0; i < ARRAY_SIZE / 2; i++) {
        removeLast(&list);
    }

    printf("Modified List: ");
    display(&list);

    return 0;
}