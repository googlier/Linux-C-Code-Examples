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
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void shuffleList(LinkedList* list) {
    srand(time(NULL));
    int count = 0;
    Node* temp = list->head;
    while (temp != NULL) {
        count++;
        temp = temp->next;
    }
    int* indices = (int*)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) {
        indices[i] = i;
    }
    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tempIndex = indices[i];
        indices[i] = indices[j];
        indices[j] = tempIndex;
    }
    temp = list->head;
    for (int i = 0; i < count; i++) {
        temp->data = indices[i] + 1;
        temp = temp->next;
    }
    free(indices);
}

int main() {
    LinkedList* list = createLinkedList();
    for (int i = 1; i <= 10; i++) {
        append(list, i);
    }
    printf("Original List:\n");
    printList(list);
    shuffleList(list);
    printf("Shuffled List:\n");
    printList(list);
    return 0;
}