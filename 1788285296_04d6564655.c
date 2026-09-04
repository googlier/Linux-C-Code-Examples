#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void addNode(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void shuffleList(LinkedList *list) {
    srand(time(NULL));
    Node *current = list->head;
    while (current != NULL) {
        Node *swap = current->next;
        if (swap != NULL) {
            int temp = current->data;
            current->data = swap->data;
            swap->data = temp;
        }
        current = current->next;
    }
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    list.head = NULL;

    addNode(&list, 1);
    addNode(&list, 2);
    addNode(&list, 3);
    addNode(&list, 4);
    addNode(&list, 5);

    printf("Original List: ");
    printList(&list);

    shuffleList(&list);

    printf("Shuffled List: ");
    printList(&list);

    return 0;
}