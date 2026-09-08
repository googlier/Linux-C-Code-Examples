#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

typedef struct PlayerQueue {
    Player *players;
    int front;
    int rear;
    int capacity;
    int size;
} PlayerQueue;

PlayerQueue *createQueue(int capacity) {
    PlayerQueue *queue = (PlayerQueue *)malloc(sizeof(PlayerQueue));
    queue->capacity = capacity;
    queue->players = (Player *)malloc(capacity * sizeof(Player));
    queue->front = queue->size = 0;
    queue->rear = capacity - 1;
    return queue;
}

int isFull(PlayerQueue *queue) {
    return (queue->size == queue->capacity);
}

int isEmpty(PlayerQueue *queue) {
    return (queue->size == 0);
}

void enqueue(PlayerQueue *queue, Player player) {
    if (isFull(queue))
        return;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->players[queue->rear] = player;
    queue->size = queue->size + 1;
}

Player dequeue(PlayerQueue *queue) {
    if (isEmpty(queue))
        return (Player){};
    Player player = queue->players[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size = queue->size - 1;
    return player;
}

void freeQueue(PlayerQueue *queue) {
    free(queue->players);
    free(queue);
}

int main() {
    srand(time(0));

    PlayerQueue *queue = createQueue(10);

    char names[][MAX_NAME_LENGTH] = {
        "Alice",
        "Bob",
        "Charlie",
        "David",
        "Eve",
        "Frank",
        "Grace",
        "Hannah",
        "Ivy",
        "Jack"
    };

    for (int i = 0; i < 10; i++) {
        Player player = {names[i], rand() % 100};
        enqueue(queue, player);
    }

    printf("Players waiting in line:\n");
    while (!isEmpty(queue)) {
        Player player = dequeue(queue);
        printf("Name: %s, Score: %d\n", player.name, player.score);
    }

    freeQueue(queue);
    return 0;
}