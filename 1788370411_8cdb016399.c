#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct node {
    int data;
    struct node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void insert(LinkedList *list, int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < MAX; i++) {
        insert(&list, rand() % 100);
    }

    printList(&list);

    return 0;
}