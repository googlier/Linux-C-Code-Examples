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
    Node* tail;
} Queue;

void enqueue(Queue* q, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = NULL;
    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

int dequeue(Queue* q) {
    if (q->head == NULL) {
        return -1; // Queue is empty
    }
    Node* temp = q->head;
    int value = temp->data;
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return value;
}

void fillArray(int arr[], int size) {
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

int main() {
    Queue q;
    q.head = q.tail = NULL;

    int arr[SIZE];
    fillArray(arr, SIZE);

    printf("Original Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    for (int i = 0; i < SIZE; i++) {
        enqueue(&q, arr[i]);
    }

    printf("Processed Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", dequeue(&q));
    }
    printf("\n");

    return 0;
}