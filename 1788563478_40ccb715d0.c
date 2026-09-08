#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int data;
} Node;

typedef struct {
    Node** nodes;
    int size;
    int capacity;
} HashTable;

HashTable* createHashTable(int capacity) {
    HashTable* ht = (HashTable*)malloc(sizeof(HashTable));
    ht->nodes = (Node**)malloc(capacity * sizeof(Node*));
    ht->size = 0;
    ht->capacity = capacity;
    for (int i = 0; i < capacity; i++) {
        ht->nodes[i] = NULL;
    }
    return ht;
}

int hash(int key, int capacity) {
    return key % capacity;
}

void insert(HashTable* ht, int key) {
    int index = hash(key, ht->capacity);
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = key;
    ht->nodes[index] = newNode;
    ht->size++;
}

int search(HashTable* ht, int key) {
    int index = hash(key, ht->capacity);
    Node* node = ht->nodes[index];
    if (node != NULL) {
        return node->data;
    }
    return -1;
}

void freeHashTable(HashTable* ht) {
    for (int i = 0; i < ht->capacity; i++) {
        Node* node = ht->nodes[i];
        if (node != NULL) {
            free(node);
        }
    }
    free(ht->nodes);
    free(ht);
}

int main() {
    srand(time(NULL));
    int capacity = 10;
    HashTable* ht = createHashTable(capacity);
    for (int i = 0; i < capacity; i++) {
        insert(ht, rand() % 100);
    }
    int key = rand() % 100;
    int result = search(ht, key);
    if (result != -1) {
        printf("Key %d found in HashTable\n", key);
    } else {
        printf("Key %d not found in HashTable\n", key);
    }
    freeHashTable(ht);
    return 0;
}