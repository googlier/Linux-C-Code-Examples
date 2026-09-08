#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void shuffle(LinkedList* list) {
    if (list->head == NULL || list->head->next == NULL) return;
    Node* curr = list->head;
    Node* prev = NULL;
    srand(time(NULL));
    while (curr != NULL) {
        int random = rand() % (curr->data + 1);
        Node* temp = list->head;
        for (int i = 0; i < random; i++) {
            temp = temp->next;
        }
        int tempData = curr->data;
        curr->data = temp->data;
        temp->data = tempData;
        prev = curr;
        curr = curr->next;
    }
}

int main() {
    LinkedList list;
    list.head = NULL;
    for (int i = 0; i < SIZE; i++) {
        append(&list, i);
    }
    printf("Original list: ");
    printList(&list);
    shuffle(&list);
    printf("Shuffled list: ");
    printList(&list);
    return 0;
}