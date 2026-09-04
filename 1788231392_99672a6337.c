#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        return -1; // Empty list
    }
    Node* temp = list->head;
    int data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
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
    srand(time(NULL));
    LinkedList list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }
    printf("Original list: ");
    printList(&list);
    int popped = pop(&list);
    printf("Popped element: %d\n", popped);
    printf("List after pop: ");
    printList(&list);
    return 0;
}