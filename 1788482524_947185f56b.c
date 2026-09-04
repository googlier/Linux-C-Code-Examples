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

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void appendNode(LinkedList* list, int data) {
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

int getNthNode(LinkedList* list, int n) {
    Node* temp = list->head;
    int count = 0;
    while (temp != NULL) {
        if (count == n) {
            return temp->data;
        }
        count++;
        temp = temp->next;
    }
    return -1;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        appendNode(&list, rand() % 100);
    }
    int n = rand() % 10;
    printf("Data at position %d is %d\n", n, getNthNode(&list, n));
    return 0;
}