#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} Queue;

Queue* createQueue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = queue->tail = NULL;
    return queue;
}

void enqueue(Queue* queue, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;
    if (queue->tail == NULL) {
        queue->head = queue->tail = newNode;
    } else {
        queue->tail->next = newNode;
        queue->tail = newNode;
    }
}

Item dequeue(Queue* queue) {
    if (queue->head == NULL) {
        printf("Queue is empty\n");
        exit(1);
    }
    Node* temp = queue->head;
    Item item = temp->data;
    queue->head = temp->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    free(temp);
    return item;
}

void displayQueue(Queue* queue) {
    if (queue->head == NULL) {
        printf("Queue is empty\n");
        return;
    }
    Node* temp = queue->head;
    while (temp != NULL) {
        printf("ID: %d, Name: %s, Value: %d\n", temp->data.id, temp->data.name, temp->data.value);
        temp = temp->next;
    }
}

int main() {
    srand(time(NULL));
    Queue* queue = createQueue();
    Item items[10];
    for (int i = 0; i < 10; i++) {
        items[i].id = i + 1;
        snprintf(items[i].name, sizeof(items[i].name), "Item%d", i + 1);
        items[i].value = rand() % 100;
        enqueue(queue, items[i]);
    }
    printf("Original Queue:\n");
    displayQueue(queue);
    printf("\nDequeued Items:\n");
    for (int i = 0; i < 10; i++) {
        Item item = dequeue(queue);
        printf("ID: %d, Name: %s, Value: %d\n", item.id, item.name, item.value);
    }
    return 0;
}