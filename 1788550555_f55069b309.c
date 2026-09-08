#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void push(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        printf("List is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int value = temp->data;
    list->head = temp->next;
    free(temp);
    list->count--;
    return value;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list = {NULL, 0};

    for (int i = 0; i < ARRAY_SIZE; i++) {
        push(&list, rand() % 100);
    }

    printList(&list);

    for (int i = 0; i < ARRAY_SIZE / 2; i++) {
        pop(&list);
    }

    printList(&list);

    return 0;
}