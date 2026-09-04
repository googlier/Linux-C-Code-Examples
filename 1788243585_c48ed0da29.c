#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

Item* create_item(int value) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->value = value;
    return item;
}

void destroy_item(Item* item) {
    free(item);
}

typedef struct Node {
    Item* data;
    struct Node* next;
} Node;

Node* create_node(Item* data) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void destroy_node(Node* node) {
    destroy_item(node->data);
    free(node);
}

typedef struct {
    Node* head;
    Node* tail;
} Queue;

Queue* create_queue() {
    Queue* queue = (Queue*)malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    return queue;
}

void destroy_queue(Queue* queue) {
    Node* current = queue->head;
    while (current != NULL) {
        Node* next = current->next;
        destroy_node(current);
        current = next;
    }
    free(queue);
}

void enqueue(Queue* queue, Item* data) {
    Node* node = create_node(data);
    if (queue->tail == NULL) {
        queue->head = queue->tail = node;
    } else {
        queue->tail->next = node;
        queue->tail = node;
    }
}

Item* dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return NULL;
    }
    Node* node = queue->head;
    Item* data = node->data;
    queue->head = node->next;
    if (queue->head == NULL) {
        queue->tail = NULL;
    }
    destroy_node(node);
    return data;
}

int main() {
    srand(time(NULL));
    Queue* queue = create_queue();
    for (int i = 0; i < 10; i++) {
        Item* item = create_item(rand() % 100);
        enqueue(queue, item);
    }
    while (queue->head != NULL) {
        Item* item = dequeue(queue);
        printf("%d ", item->value);
        destroy_item(item);
    }
    destroy_queue(queue);
    return 0;
}