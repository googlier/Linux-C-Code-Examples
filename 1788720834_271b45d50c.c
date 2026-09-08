#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void append(LinkedList* list, int value) {
    Node* newNode = createNode(value);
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
    srand(time(NULL));
    Node* current = list->head;
    Node* temp;
    Node* prev;
    int i, j;

    while (current != NULL) {
        prev = current;
        temp = current->next;
        for (i = 0; i < rand() % (MAX - 1); i++) {
            if (temp == NULL) {
                temp = list->head;
            } else {
                temp = temp->next;
            }
        }
        int swap = current->value;
        current->value = temp->value;
        temp->value = swap;
        current = current->next;
    }
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    initList(&list);
    for (int i = 1; i <= 10; i++) {
        append(&list, i);
    }
    printf("Original List: ");
    printList(&list);
    shuffleList(&list);
    printf("Shuffled List: ");
    printList(&list);
    return 0;
}