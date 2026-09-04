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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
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

void shuffleList(LinkedList* list) {
    int n = 0;
    Node* temp = list->head;
    while (temp != NULL) {
        n++;
        temp = temp->next;
    }
    int* indices = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        indices[i] = i;
    }
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tempIndex = indices[i];
        indices[i] = indices[j];
        indices[j] = tempIndex;
    }
    temp = list->head;
    int currentIndex = 0;
    while (temp != NULL) {
        temp->data = indices[currentIndex];
        currentIndex++;
        temp = temp->next;
    }
    free(indices);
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
    append(list, 1);
    append(list, 2);
    append(list, 3);
    append(list, 4);
    append(list, 5);
    append(list, 6);
    append(list, 7);
    append(list, 8);
    append(list, 9);
    append(list, 10);
    printf("Original List: ");
    printList(list);
    shuffleList(list);
    printf("Shuffled List: ");
    printList(list);
    return 0;
}