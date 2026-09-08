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
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = NULL;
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

Element* getElementByIndex(LinkedList* list, int index) {
    Node* temp = list->head;
    int i = 0;
    while (temp != NULL) {
        if (i == index) {
            return &temp->data;
        }
        temp = temp->next;
        i++;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Element element = {rand() % 100};
        append(&list, element);
    }

    int index = rand() % 10;
    Element* element = getElementByIndex(&list, index);

    if (element != NULL) {
        printf("Element at index %d: %d\n", index, element->value);
    } else {
        printf("Element not found at index %d\n", index);
    }

    return 0;
}