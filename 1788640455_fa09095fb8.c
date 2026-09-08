#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct for a Node in a LinkedList
typedef struct Node {
    int data;
    struct Node *next;
} Node;

// Define a struct for a LinkedList
typedef struct LinkedList {
    Node *head;
} LinkedList;

// Function to create a new Node
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to insert a Node at the end of the LinkedList
void insertNode(LinkedList* list, int data) {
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

// Function to remove a Node with a specific value from the LinkedList
void removeNode(LinkedList* list, int data) {
    Node* temp = list->head;
    Node* prev = NULL;
    while (temp != NULL) {
        if (temp->data == data) {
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

// Function to print the LinkedList
void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

// Design Pattern: Singleton
LinkedList* getList() {
    static LinkedList* list = NULL;
    if (list == NULL) {
        list = (LinkedList*)malloc(sizeof(LinkedList));
        list->head = NULL;
    }
    return list;
}

int main() {
    srand(time(0));
    LinkedList* list = getList();
    for (int i = 0; i < 10; i++) {
        insertNode(list, rand() % 100);
    }
    printList(list);
    removeNode(list, 50);
    printList(list);
    return 0;
}