#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        return -1; // Stack underflow
    }
    Node* temp = list->head;
    int poppedData = temp->data;
    list->head = temp->next;
    free(temp);
    return poppedData;
}

void reverse(LinkedList* list) {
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

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&list, rand() % 100);
    }

    printf("Original List:\n");
    printList(&list);

    reverse(&list);

    printf("Reversed List:\n");
    printList(&list);

    return 0;
}