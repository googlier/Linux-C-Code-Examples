#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int value;
} Node;

typedef struct {
    Node** nodes;
    int size;
} Bag;

Bag* createBag() {
    Bag* bag = (Bag*)malloc(sizeof(Bag));
    bag->nodes = (Node**)malloc(sizeof(Node*) * MAX_SIZE);
    bag->size = 0;
    return bag;
}

void addNode(Bag* bag, int value) {
    if (bag->size < MAX_SIZE) {
        Node* node = (Node*)malloc(sizeof(Node));
        node->value = value;
        bag->nodes[bag->size++] = node;
    }
}

int getRandomNodeValue(Bag* bag) {
    if (bag->size > 0) {
        int index = rand() % bag->size;
        return bag->nodes[index]->value;
    }
    return -1;
}

void freeBag(Bag* bag) {
    for (int i = 0; i < bag->size; i++) {
        free(bag->nodes[i]);
    }
    free(bag->nodes);
    free(bag);
}

int main() {
    srand(time(NULL));
    Bag* bag = createBag();
    addNode(bag, 10);
    addNode(bag, 20);
    addNode(bag, 30);
    int value = getRandomNodeValue(bag);
    printf("Random Node Value: %d\n", value);
    freeBag(bag);
    return 0;
}