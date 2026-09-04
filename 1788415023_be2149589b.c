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

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void deleteNode(LinkedList* list, int key) {
    Node* temp = list->head;
    Node* prev = NULL;
    if (temp != NULL && temp->data == key) {
        list->head = temp->next;
        free(temp);
        return;
    }
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }
    if (temp == NULL) return;
    prev->next = temp->next;
    free(temp);
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % 100);
    }
    printf("Original list: ");
    printList(&list);
    deleteNode(&list, 50);
    printf("List after deleting 50: ");
    printList(&list);
    return 0;
}