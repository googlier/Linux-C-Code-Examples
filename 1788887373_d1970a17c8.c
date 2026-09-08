#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList *list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtBeginning(LinkedList *list, int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int getNthNode(LinkedList *list, int n) {
    Node *current = list->head;
    int count = 0;
    while (current != NULL) {
        if (count == n)
            return current->data;
        count++;
        current = current->next;
    }
    return -1;
}

void deleteList(LinkedList *list) {
    Node *current = list->head;
    Node *next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList *list = createLinkedList();

    for (int i = 0; i < MAX_NUM; i++) {
        insertAtBeginning(list, rand() % 100);
    }

    int n = rand() % MAX_NUM;
    int nthNode = getNthNode(list, n);
    if (nthNode != -1) {
        printf("Value at index %d is %d\n", n, nthNode);
    } else {
        printf("Index out of bounds\n");
    }

    deleteList(list);
    return 0;
}