#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element element;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->element = element;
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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->element.data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    srand(time(0));

    for (int i = 0; i < 10; i++) {
        Element element;
        element.data = rand() % 100;
        append(&list, element);
    }

    printList(&list);

    return 0;
}