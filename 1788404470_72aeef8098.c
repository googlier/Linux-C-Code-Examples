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

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int removeNode(LinkedList* list, int key) {
    Node* current = list->head;
    Node* prev = NULL;
    while (current != NULL && current->data != key) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) return -1;
    if (prev == NULL) list->head = current->next;
    else prev->next = current->next;
    free(current);
    return 0;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }

    printList(&list);

    int key = rand() % 100;
    printf("Removing %d from the list...\n", key);
    removeNode(&list, key);

    printList(&list);

    return 0;
}