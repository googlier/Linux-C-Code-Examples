#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int number;
} Node;

Node* createNode(int num) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->number = num;
    return newNode;
}

void insertNode(Node** head, Node* newNode) {
    newNode->number = rand() % MAX;
    Node* current = *head;
    if (current == NULL) {
        *head = newNode;
    } else {
        while (current->number < newNode->number) {
            if (current->next == NULL) {
                current->next = newNode;
                return;
            }
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d -> ", current->number);
        current = current->next;
    }
    printf("NULL\n");
}

void freeList(Node* head) {
    Node* current = head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    srand(time(0));
    Node* head = NULL;
    int i;

    for (i = 0; i < 10; i++) {
        insertNode(&head, createNode(rand()));
    }

    printList(head);

    freeList(head);

    return 0;
}