#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void append(LinkedList* list, Element data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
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
    list->count++;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
    list->count = 0;
}

int main() {
    srand(time(NULL));

    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Element elem = {rand() % 100};
        append(&list, elem);
    }

    printList(&list);

    freeList(&list);

    return 0;
}