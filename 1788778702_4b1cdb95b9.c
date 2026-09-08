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

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Data data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertNode(LinkedList* list, Data data) {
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

Data deleteNode(LinkedList* list, int index) {
    Node* current = list->head;
    Node* previous = NULL;
    Data data;
    int i = 0;
    while (current != NULL && i < index) {
        previous = current;
        current = current->next;
        i++;
    }
    if (current == NULL) {
        printf("Index out of range\n");
        return (Data){0};
    }
    if (previous == NULL) {
        list->head = current->next;
    } else {
        previous->next = current->next;
    }
    data = current->data;
    free(current);
    return data;
}

void displayList(LinkedList* list) {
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
    insertNode(&list, data1);
    insertNode(&list, data2);
    insertNode(&list, data3);
    displayList(&list);
    Data deletedData = deleteNode(&list, 1);
    printf("Deleted data: %d\n", deletedData.value);
    displayList(&list);
    return 0;
}