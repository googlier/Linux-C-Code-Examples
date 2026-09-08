#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element value;
    struct Node* next;
} Node;

Node* createNode(Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void insertNode(Node** head, Element value) {
    Node* newNode = createNode(value);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->value.data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Element element = {rand() % 100};
        insertNode(&head, element);
    }

    printList(head);

    return 0;
}