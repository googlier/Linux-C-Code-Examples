#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} Queue;

Queue* createQueue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->head = q->tail = NULL;
    q->size = 0;
    return q;
}

void enqueue(Queue* q, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
    newNode->next = NULL;

    if (q->tail == NULL) {
        q->head = q->tail = newNode;
    } else {
        q->tail->next = newNode;
        q->tail = newNode;
    }
    q->size++;
}

Item dequeue(Queue* q) {
    if (q->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }

    Node* temp = q->head;
    Item item = temp->item;

    q->head = q->head->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    q->size--;

    free(temp);
    return item;
}

void printQueue(Queue* q) {
    Node* temp = q->head;
    while (temp != NULL) {
        printf("%d ", temp->item.value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Queue* q = createQueue();

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        enqueue(q, item);
    }

    printQueue(q);

    for (int i = 0; i < 5; i++) {
        Item item = dequeue(q);
        printf("Dequeued: %d\n", item.value);
    }

    printQueue(q);

    free(q);
    return 0;
}