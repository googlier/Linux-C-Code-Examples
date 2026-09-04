#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
    int next;
} Node;

typedef struct {
    Node *table[SIZE];
} HashTable;

void initTable(HashTable *ht) {
    for (int i = 0; i < SIZE; i++) {
        ht->table[i] = NULL;
    }
}

int hash(int key) {
    return key % SIZE;
}

void insert(HashTable *ht, int key) {
    int index = hash(key);
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = key;
    newNode->next = ht->table[index];
    ht->table[index] = newNode;
}

int search(HashTable *ht, int key) {
    int index = hash(key);
    Node *current = ht->table[index];
    while (current != NULL) {
        if (current->data == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void freeTable(HashTable *ht) {
    for (int i = 0; i < SIZE; i++) {
        Node *current = ht->table[i];
        while (current != NULL) {
            Node *temp = current;
            current = current->next;
            free(temp);
        }
    }
}

int main() {
    srand(time(NULL));
    HashTable ht;
    initTable(&ht);

    for (int i = 0; i < 5; i++) {
        int key = rand() % 100;
        insert(&ht, key);
    }

    int searchKey = rand() % 100;
    if (search(&ht, searchKey)) {
        printf("Key %d found in hash table\n", searchKey);
    } else {
        printf("Key %d not found in hash table\n", searchKey);
    }

    freeTable(&ht);
    return 0;
}