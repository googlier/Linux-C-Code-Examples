#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int number;
} Element;

typedef struct {
    Element *elements;
    int count;
    int capacity;
} List;

List* createList() {
    List *list = (List*) malloc(sizeof(List));
    list->elements = (Element*) malloc(sizeof(Element) * 10);
    list->count = 0;
    list->capacity = 10;
    return list;
}

void addElement(List *list, int number) {
    if (list->count == list->capacity) {
        list->capacity *= 2;
        list->elements = (Element*) realloc(list->elements, sizeof(Element) * list->capacity);
    }
    list->elements[list->count].number = number;
    list->count++;
}

void printList(List *list) {
    for (int i = 0; i < list->count; i++) {
        printf("%d ", list->elements[i].number);
    }
    printf("\n");
}

void destroyList(List *list) {
    free(list->elements);
    free(list);
}

int main() {
    List *list = createList();
    for (int i = 0; i < 20; i++) {
        addElement(list, rand() % 100);
    }
    printList(list);
    destroyList(list);
    return 0;
}