#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void insertAtBeginning(LinkedList* list, Element value) {
    Node* newNode = createNode(value);
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->value.data);
        current = current->next;
    }
    printf("\n");
}

void reverseList(LinkedList* list) {
    Node* prev = NULL;
    Node* current = list->head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Element value = {rand() % 100};
        insertAtBeginning(&list, value);
    }

    printf("Original List: ");
    printList(&list);

    reverseList(&list);

    printf("Reversed List: ");
    printList(&list);

    return 0;
}