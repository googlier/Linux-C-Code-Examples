#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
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
        printf("List is empty\n");
        return -1;
    }
    Node* temp = list->head;
    int popped = temp->data;
    list->head = list->head->next;
    free(temp);
    return popped;
}

int peek(LinkedList* list) {
    if (list->head == NULL) {
        printf("List is empty\n");
        return -1;
    }
    return list->head->data;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        push(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int popped = pop(&list);
    printf("Popped Element: %d\n", popped);

    printf("List After Pop: ");
    printList(&list);

    int peeked = peek(&list);
    printf("Peeked Element: %d\n", peeked);

    printf("List After Peek: ");
    printList(&list);

    return 0;
}