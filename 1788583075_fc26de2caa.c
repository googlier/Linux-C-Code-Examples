#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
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

int search(LinkedList* list, int value) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data == value) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void deleteNode(LinkedList* list, int value) {
    Node* temp = list->head;
    Node* prev = NULL;
    while (temp != NULL) {
        if (temp->data == value) {
            if (prev == NULL) {
                list->head = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

void freeList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % MAX_NUM);
    }

    int searchValue = rand() % MAX_NUM;
    if (search(&list, searchValue)) {
        printf("Value %d found in the list\n", searchValue);
    } else {
        printf("Value %d not found in the list\n", searchValue);
    }

    deleteNode(&list, rand() % MAX_NUM);
    freeList(&list);

    return 0;
}