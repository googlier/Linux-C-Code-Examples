#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    int value;
} KeyValuePair;

typedef struct Node {
    KeyValuePair data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, KeyValuePair data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("Name: %s, Value: %d\n", current->data.name, current->data.value);
        current = current->next;
    }
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initList(&list);

    KeyValuePair data1 = {"apple", 10};
    KeyValuePair data2 = {"banana", 20};
    KeyValuePair data3 = {"cherry", 30};

    append(&list, data1);
    append(&list, data2);
    append(&list, data3);

    printList(&list);

    freeList(&list);

    return 0;
}