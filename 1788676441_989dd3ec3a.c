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

void append(LinkedList* list, int data) {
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
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void shuffle(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        int random = rand() % MAX_SIZE;
        Node* randomNode = list->head;
        for (int i = 0; i < random; i++) {
            randomNode = randomNode->next;
        }
        int swap = temp->data;
        temp->data = randomNode->data;
        randomNode->data = swap;
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < MAX_SIZE; i++) {
        append(&list, i);
    }

    shuffle(&list);

    printList(&list);

    return 0;
}