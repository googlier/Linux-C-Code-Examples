#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

Node* createNode(Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtBeginning(LinkedList* list, Element value) {
    Node* newNode = createNode(value);
    newNode->next = list->head;
    list->head = newNode;
}

void insertAtEnd(LinkedList* list, Element value) {
    Node* newNode = createNode(value);
    if (list->head == NULL) {
        list->head = newNode;
        return;
    }
    Node* temp = list->head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

void destroyList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        Element element = {rand() % 100};
        insertAtEnd(list, element);
    }
    printf("Original List: ");
    printList(list);
    destroyList(list);
    return 0;
}