#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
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

void shuffleList(LinkedList* list) {
    Node* temp = list->head;
    int* array = (int*)malloc(SIZE * sizeof(int));
    int i = 0;
    while (temp != NULL) {
        array[i++] = temp->data;
        temp = temp->next;
    }
    srand(time(NULL));
    for (i = SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
    temp = list->head;
    i = 0;
    while (temp != NULL) {
        temp->data = array[i++];
        temp = temp->next;
    }
    free(array);
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList* list = createLinkedList();
    for (int i = 0; i < SIZE; i++) {
        insertNode(list, i);
    }
    shuffleList(list);
    printList(list);
    return 0;
}