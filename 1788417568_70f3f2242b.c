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
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void swapNodes(LinkedList* list, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *currX = list->head;
    while (currX && currX->data != x) {
        prevX = currX;
        currX = currX->next;
    }

    Node* prevY = NULL, *currY = list->head;
    while (currY && currY->data != y) {
        prevY = currY;
        currY = currY->next;
    }

    if (currX == NULL || currY == NULL) return;

    if (prevX != NULL) {
        prevX->next = currY;
    } else {
        list->head = currY;
    }

    if (prevY != NULL) {
        prevY->next = currX;
    } else {
        list->head = currX;
    }

    Node* temp = currX->next;
    currX->next = currY->next;
    currY->next = temp;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list = {NULL};
    int arr[] = {5, 3, 8, 4, 2};
    int n = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < n; i++) {
        append(&list, arr[i]);
    }

    int x = arr[rand() % n];
    int y = arr[rand() % n];
    while (x == y) {
        y = arr[rand() % n];
    }

    swapNodes(&list, x, y);

    printList(&list);

    return 0;
}