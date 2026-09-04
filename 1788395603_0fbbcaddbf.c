#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        fprintf(stderr, "List is empty\n");
        exit(1);
    }
    Node* temp = list->head;
    int value = temp->data;
    list->head = temp->next;
    free(temp);
    return value;
}

int isEmpty(LinkedList* list) {
    return (list->head == NULL);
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
    LinkedList list;
    list.head = NULL;

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        push(&list, rand() % 100);
    }

    printf("Original list:\n");
    printList(&list);

    while (!isEmpty(&list)) {
        printf("Popped: %d\n", pop(&list));
    }

    return 0;
}