#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->number = value;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void shuffle(LinkedList* list, int length) {
    srand(time(NULL));
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node* temp = list->head;
        Node* nodeI = NULL;
        Node* nodeJ = NULL;
        int count = 0;

        while (temp != NULL) {
            if (count == i) {
                nodeI = temp;
            } else if (count == j) {
                nodeJ = temp;
            }
            temp = temp->next;
            count++;
        }

        int tempValue = nodeI->number;
        nodeI->number = nodeJ->number;
        nodeJ->number = tempValue;
    }
}

int main() {
    LinkedList list;
    list.head = NULL;

    append(&list, 1);
    append(&list, 2);
    append(&list, 3);
    append(&list, 4);
    append(&list, 5);

    int length = 5;
    shuffle(&list, length);

    Node* current = list.head;
    while (current != NULL) {
        printf("%d ", current->number);
        current = current->next;
    }

    return 0;
}