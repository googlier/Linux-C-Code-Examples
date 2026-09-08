#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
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
        return -1;
    }
    Node *temp = list->head;
    int data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
}

void display(LinkedList *list) {
    Node *temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        push(&list, rand() % 100);
    }

    printf("Original List: ");
    display(&list);

    for (int i = 0; i < 5; i++) {
        int popped = pop(&list);
        printf("Popped: %d\n", popped);
    }

    printf("Updated List: ");
    display(&list);

    return 0;
}