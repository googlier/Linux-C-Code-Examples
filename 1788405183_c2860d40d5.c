#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} List;

void initList(List *list) {
    list->head = NULL;
}

void append(List *list, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node *temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void printList(List *list) {
    Node *temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    List myList;
    initList(&myList);
    append(&myList, 10);
    append(&myList, 20);
    append(&myList, 30);
    printList(&myList);
    return 0;
}