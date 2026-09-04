#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct Node {
    char data[MAX_LENGTH];
    struct Node* next;
} Node;

typedef struct Queue {
    Node* front;
    Node* rear;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->front = q->rear = NULL;
    return q;
}

int isEmpty(Queue* q) {
    return (q->front == NULL);
}

void enqueue(Queue* q, char* data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->data, data);
    newNode->next = NULL;
    if (q->rear == NULL) {
        q->front = q->rear = newNode;
        return;
    }
    q->rear->next = newNode;
    q->rear = newNode;
}

char* dequeue(Queue* q) {
    if (isEmpty(q)) {
        return NULL;
    }
    Node* temp = q->front;
    char* data = (char*)malloc(MAX_LENGTH * sizeof(char));
    strcpy(data, temp->data);
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    return data;
}

void destroyQueue(Queue* q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
    free(q);
}

void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

int main() {
    Queue* q = createQueue();
    enqueue(q, "Hello");
    enqueue(q, "World");
    enqueue(q, "!");

    char* reversedString = (char*)malloc(MAX_LENGTH * sizeof(char));
    strcpy(reversedString, dequeue(q));
    reverseString(reversedString);
    printf("%s ", reversedString);

    strcpy(reversedString, dequeue(q));
    reverseString(reversedString);
    printf("%s ", reversedString);

    strcpy(reversedString, dequeue(q));
    reverseString(reversedString);
    printf("%s ", reversedString);

    free(reversedString);
    destroyQueue(q);

    return 0;
}