#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

Node* createNode(Element data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void addNode(LinkedList* list, Element data) {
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

void shuffleArray(Element arr[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");
}

void destroyList(LinkedList* list) {
    Node* temp;
    while (list->head != NULL) {
        temp = list->head;
        list->head = list->head->next;
        free(temp);
    }
}

int main() {
    Element arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i].value = i + 1;
    }

    shuffleArray(arr, SIZE);

    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < SIZE; i++) {
        addNode(&list, arr[i]);
    }

    printList(&list);

    destroyList(&list);

    return 0;
}