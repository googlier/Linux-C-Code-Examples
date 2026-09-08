#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int data;
} Node;

Node* createNode(int id, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->id = id;
    newNode->data = data;
    return newNode;
}

void printNode(Node* node) {
    printf("ID: %d, Data: %d\n", node->id, node->data);
}

typedef struct {
    Node* nodes[100];
    int count;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->count = 0;
    return list;
}

void addNode(LinkedList* list, Node* node) {
    if (list->count < 100) {
        list->nodes[list->count++] = node;
    }
}

void printList(LinkedList* list) {
    for (int i = 0; i < list->count; i++) {
        printNode(list->nodes[i]);
    }
}

void insertNodeAt(LinkedList* list, Node* node, int index) {
    if (index >= 0 && index <= list->count) {
        for (int i = list->count; i > index; i--) {
            list->nodes[i] = list->nodes[i - 1];
        }
        list->nodes[index] = node;
        list->count++;
    }
}

int main() {
    srand(time(NULL));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < 10; i++) {
        Node* node = createNode(i, rand() % 100);
        addNode(list, node);
    }
    printList(list);
    Node* newNode = createNode(100, 500);
    insertNodeAt(list, newNode, 5);
    printList(list);
    return 0;
}