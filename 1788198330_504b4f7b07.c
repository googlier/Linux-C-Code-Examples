#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void append(LinkedList* list, Data data) {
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
}

Data pop(LinkedList* list) {
    if (list->head == NULL) {
        Data emptyData = {0};
        return emptyData;
    }

    Node* temp = list->head;
    Data data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
}

void freeLinkedList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        append(&list, data);
    }

    while (list.head != NULL) {
        Data data = pop(&list);
        printf("%d\n", data.value);
    }

    freeLinkedList(&list);
    return 0;
}