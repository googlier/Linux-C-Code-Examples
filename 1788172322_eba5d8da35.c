#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, Data data) {
    Node* newNode = createNode(data);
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

int search(LinkedList* list, int target) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data.value == target) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void freeList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    Data data[] = {{10}, {20}, {30}, {40}, {50}};
    for (int i = 0; i < 5; i++) {
        append(&list, data[i]);
    }

    int target = 30;
    if (search(&list, target)) {
        printf("Element %d found in the list\n", target);
    } else {
        printf("Element %d not found in the list\n", target);
    }

    freeList(&list);
    return 0;
}