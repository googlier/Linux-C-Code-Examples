#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct Node {
    char word[MAX_WORD_LENGTH];
    struct Node *next;
} Node;

typedef struct {
    Node *head;
    Node *tail;
} Queue;

void initQueue(Queue *q) {
    q->head = q->tail = NULL;
}

int isEmpty(Queue *q) {
    return q->head == NULL;
}

void enqueue(Queue *q, char *word) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    strcpy(newNode->word, word);
    newNode->next = NULL;
    if (isEmpty(q)) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
}

char *dequeue(Queue *q) {
    if (isEmpty(q)) {
        return NULL;
    }
    Node *temp = q->head;
    char *word = (char *)malloc((MAX_WORD_LENGTH + 1) * sizeof(char));
    strcpy(word, temp->word);
    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(temp);
    return word;
}

void destroyQueue(Queue *q) {
    while (!isEmpty(q)) {
        free(dequeue(q));
    }
}

int main() {
    Queue q;
    initQueue(&q);
    enqueue(&q, "Hello");
    enqueue(&q, "World");
    enqueue(&q, "C Programming");
    enqueue(&q, "Design Patterns");
    enqueue(&q, "Queue");

    while (!isEmpty(&q)) {
        char *word = dequeue(&q);
        printf("%s\n", word);
        free(word);
    }

    destroyQueue(&q);
    return 0;
}