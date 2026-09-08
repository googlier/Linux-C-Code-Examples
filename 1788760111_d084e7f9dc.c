#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void append(LinkedList* list, int data) {
    Node* newNode = createNode(data);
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

void swapNodes(LinkedList* list, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *curX = list->head;
    while (curX && curX->data != x) {
        prevX = curX;
        curX = curX->next;
    }

    Node* prevY = NULL, *curY = list->head;
    while (curY && curY->data != y) {
        prevY = curY;
        curY = curY->next;
    }

    if (curX == NULL || curY == NULL) return;

    if (prevX != NULL) {
        prevX->next = curY;
    } else {
        list->head = curY;
    }

    if (prevY != NULL) {
        prevY->next = curX;
    } else {
        list->head = curX;
    }

    Node* temp = curX->next;
    curX->next = curY->next;
    curY->next = temp;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int x, y;
    x = rand() % 100;
    y = rand() % 100;
    swapNodes(&list, x, y);

    printf("List after swapping %d and %d: ", x, y);
    printList(&list);

    return 0;
}