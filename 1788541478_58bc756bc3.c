#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertElement(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = list->head;
    list->head = newNode;
}

Element getElement(LinkedList* list, int index) {
    Node* current = list->head;
    int i = 0;
    while (current != NULL && i < index) {
        current = current->next;
        i++;
    }
    if (current == NULL) {
        Element e = {0};
        return e;
    }
    return current->data;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initList(&list);

    Element elements[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        elements[i].value = rand() % 100;
        insertElement(&list, elements[i]);
    }

    for (int i = 0; i < MAX_SIZE; i++) {
        Element element = getElement(&list, i);
        printf("Element at index %d: %d\n", i, element.value);
    }

    freeList(&list);

    return 0;
}