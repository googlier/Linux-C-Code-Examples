#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtEnd(LinkedList* list, int data) {
    Node* newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
        return;
    }
    Node* temp = list->head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void mergeLists(LinkedList* list1, LinkedList* list2) {
    Node* temp1 = list1->head;
    Node* temp2 = list2->head;
    while (temp1 != NULL && temp2 != NULL) {
        Node* next1 = temp1->next;
        Node* next2 = temp2->next;
        temp1->next = temp2;
        temp2->next = next1;
        temp1 = next1;
        temp2 = next2;
    }
}

int main() {
    srand(time(NULL));
    LinkedList* list1 = createLinkedList();
    LinkedList* list2 = createLinkedList();
    for (int i = 0; i < MAX_SIZE; i++) {
        insertAtEnd(list1, rand() % 100);
        insertAtEnd(list2, rand() % 100);
    }
    printf("List 1: ");
    printList(list1);
    printf("List 2: ");
    printList(list2);
    mergeLists(list1, list2);
    printf("Merged List: ");
    printList(list1);
    return 0;
}