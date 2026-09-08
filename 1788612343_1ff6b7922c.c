#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

Node* createNode(int data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void append(LinkedList* list, int data) {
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

int getNthElement(LinkedList* list, int n) {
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

void freeList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        append(list, rand() % 100);
    }
    int nth = rand() % 10;
    int element = getNthElement(list, nth);
    printf("The %dth element is: %d\n", nth, element);
    freeList(list);
    return 0;
}