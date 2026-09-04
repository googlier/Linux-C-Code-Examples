#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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
    Node* temp = list->head;
    while (temp != NULL) {
        Node* swap = list->head;
        for (int i = 0; i < rand() % (ARRAY_SIZE - 1) + 1; i++) {
            swap = swap->next;
        }
        int tempData = temp->data;
        temp->data = swap->data;
        swap->data = tempData;
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));
    LinkedList list = {NULL};
    int array[ARRAY_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&list, array[i]);
    }

    printf("Original list: ");
    printList(&list);

    shuffle(&list);

    printf("Shuffled list: ");
    printList(&list);

    return 0;
}