#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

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

Node* createNode(Element data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertElement(LinkedList* list, Element data) {
    Node* newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

Element getElement(LinkedList* list, int index) {
    Node* temp = list->head;
    int i = 0;
    while (temp != NULL && i < index) {
        temp = temp->next;
        i++;
    }
    if (temp != NULL) {
        return temp->data;
    } else {
        Element e = {0};
        return e;
    }
}

int main() {
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < MAX; i++) {
        Element e = {rand() % 100};
        insertElement(&list, e);
    }

    for (int i = 0; i < 10; i++) {
        Element e = getElement(&list, i);
        printf("Element at index %d: %d\n", i, e.value);
    }

    return 0;
}