#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void initializeList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

Node* findNode(LinkedList *list, int value) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->data == value) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void freeList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *temp = current;
        current = current->next;
        free(temp);
    }
    list->head = NULL;
}

int main() {
    srand(time(0));
    LinkedList list;
    initializeList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    Node *foundNode = findNode(&list, 42);
    if (foundNode != NULL) {
        printf("Node found with value: %d\n", foundNode->data);
    } else {
        printf("Node not found\n");
    }

    freeList(&list);
    return 0;
}