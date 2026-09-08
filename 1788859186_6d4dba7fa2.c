#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

typedef struct {
    int key;
    char *value;
} Node;

typedef struct {
    Node **buckets;
    int size;
} HashTable;

int hashFunction(int key, int size) {
    return key % size;
}

HashTable* createHashTable(int size) {
    HashTable *ht = (HashTable*)malloc(sizeof(HashTable));
    ht->buckets = (Node**)calloc(size, sizeof(Node*));
    ht->size = size;
    return ht;
}

void insert(HashTable *ht, int key, char *value) {
    int index = hashFunction(key, ht->size);
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->key = key;
    newNode->value = strdup(value);
    newNode->next = ht->buckets[index];
    ht->buckets[index] = newNode;
}

char* search(HashTable *ht, int key) {
    int index = hashFunction(key, ht->size);
    Node *current = ht->buckets[index];
    while (current != NULL) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

void destroyHashTable(HashTable *ht) {
    for (int i = 0; i < ht->size; i++) {
        Node *current = ht->buckets[i];
        while (current != NULL) {
            Node *next = current->next;
            free(current->value);
            free(current);
            current = next;
        }
    }
    free(ht->buckets);
    free(ht);
}

int main() {
    HashTable *ht = createHashTable(SIZE);
    insert(ht, 10, "Apple");
    insert(ht, 20, "Banana");
    insert(ht, 30, "Cherry");

    char *value = search(ht, 20);
    if (value != NULL) {
        printf("Found: %s\n", value);
    } else {
        printf("Not Found\n");
    }

    destroyHashTable(ht);
    return 0;
}