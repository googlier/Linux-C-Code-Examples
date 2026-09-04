#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
} LinkedList;

void push(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList *list) {
    if (list->head == NULL) {
        printf("Stack is empty\n");
        return -1;
    }
    Node *temp = list->head;
    int data = temp->data;
    list->head = list->head->next;
    free(temp);
    return data;
}

void printList(LinkedList *list) {
    Node *temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        push(&list, rand() % 100);
    }

    printf("Original list: ");
    printList(&list);

    for (int i = 0; i < 5; i++) {
        int data = pop(&list);
        printf("Popped %d\n", data);
    }

    printf("Remaining list: ");
    printList(&list);

    return 0;
}