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

Node* find(LinkedList* list, Data data) {
    Node* temp = list->head;
    while (temp != NULL) {
        if (temp->data.value == data.value) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void removeNode(LinkedList* list, Node* node) {
    if (node == list->head) {
        list->head = node->next;
    } else {
        Node* temp = list->head;
        while (temp->next != node) {
            temp = temp->next;
        }
        temp->next = node->next;
    }
    free(node);
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    initLinkedList(&list);

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % 100};
        append(&list, data);
    }

    printList(&list);

    Node* node = find(&list, (Data){42});
    if (node != NULL) {
        printf("Node found with value 42\n");
        removeNode(&list, node);
    } else {
        printf("Node not found\n");
    }

    printList(&list);

    return 0;
}