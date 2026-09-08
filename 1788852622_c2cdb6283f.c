#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = NULL;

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
    if (list->head == NULL || list->head->next == NULL) {
        return;
    }

    Node* current = list->head;
    while (current != NULL) {
        Node* randomNode = list->head + rand() % (list->head + (current - list->head));
        int temp = current->data.value;
        current->data.value = randomNode->data.value;
        randomNode->data.value = temp;

        current = current->next;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initLinkedList(&list);

    append(&list, 1);
    append(&list, 2);
    append(&list, 3);
    append(&list, 4);
    append(&list, 5);

    printf("Original list: ");
    printList(&list);

    shuffleList(&list);

    printf("Shuffled list: ");
    printList(&list);

    return 0;
}