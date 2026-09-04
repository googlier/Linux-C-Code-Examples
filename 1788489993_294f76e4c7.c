#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void insertFront(List* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = list->head;
    list->head = newNode;
}

Element getFront(List* list) {
    if (list->head == NULL) {
        Element emptyElement = {0};
        return emptyElement;
    }
    return list->head->data;
}

void deleteFront(List* list) {
    if (list->head == NULL) {
        return;
    }
    Node* temp = list->head;
    list->head = list->head->next;
    free(temp);
}

void destroyList(List* list) {
    while (list->head != NULL) {
        deleteFront(list);
    }
}

int main() {
    srand(time(0));
    List list;
    initList(&list);

    for (int i = 0; i < 5; i++) {
        Element element = {rand() % 100};
        insertFront(&list, element);
    }

    printf("Front element: %d\n", getFront(&list).value);

    deleteFront(&list);

    printf("Front element after deletion: %d\n", getFront(&list).value);

    destroyList(&list);

    return 0;
}