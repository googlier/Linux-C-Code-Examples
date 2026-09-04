#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertAtFront(LinkedList* list, Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

Node* searchNode(LinkedList* list, int value) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.value == value) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void deleteNode(LinkedList* list, int value) {
    Node* current = list->head;
    Node* prev = NULL;

    while (current != NULL) {
        if (current->data.value == value) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    initList(&list);

    Data data1 = {10};
    Data data2 = {20};
    Data data3 = {30};

    insertAtFront(&list, data1);
    insertAtFront(&list, data2);
    insertAtFront(&list, data3);

    printList(&list);

    Node* foundNode = searchNode(&list, 20);
    if (foundNode != NULL) {
        printf("Found node with value: %d\n", foundNode->data.value);
    } else {
        printf("Node not found\n");
    }

    deleteNode(&list, 20);
    printList(&list);

    return 0;
}