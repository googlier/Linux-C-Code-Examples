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

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertAtEnd(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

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

void shuffleLinkedList(LinkedList* list) {
    int length = 0;
    Node* temp = list->head;
    while (temp != NULL) {
        length++;
        temp = temp->next;
    }

    int* array = (int*)malloc(length * sizeof(int));
    temp = list->head;
    for (int i = 0; i < length; i++) {
        array[i] = temp->data;
        temp = temp->next;
    }

    srand(time(NULL));
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }

    temp = list->head;
    for (int i = 0; i < length; i++) {
        temp->data = array[i];
        temp = temp->next;
    }

    free(array);
}

void printLinkedList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList* list = createLinkedList();

    for (int i = 0; i < MAX_SIZE; i++) {
        insertAtEnd(list, i);
    }

    printf("Original List: ");
    printLinkedList(list);

    shuffleLinkedList(list);

    printf("Shuffled List: ");
    printLinkedList(list);

    free(list->head);
    free(list);

    return 0;
}