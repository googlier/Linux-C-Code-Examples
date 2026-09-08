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
        return -1;
    }
    Node* temp = list->head;
    int value = temp->data;
    list->head = temp->next;
    free(temp);
    return value;
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        push(&list, rand() % 100);
    }

    printf("Popped elements: ");
    for (int i = 0; i < 10; i++) {
        printf("%d ", pop(&list));
    }

    return 0;
}