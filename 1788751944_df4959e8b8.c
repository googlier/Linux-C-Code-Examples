#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton *next;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            exit(1);
        }
        instance->data = rand() % 100;
        instance->next = NULL;
    }
    return instance;
}

// Problem: Implement a function to insert a new node with a random value at the end of the linked list using Singleton Pattern

void insertNode() {
    struct Singleton *newNode = getInstance();
    if (newNode == NULL) {
        return;
    }
    newNode->data = rand() % 100;

    if (instance->next == NULL) {
        instance->next = newNode;
    } else {
        struct Singleton *temp = instance;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

// Driver code
int main() {
    srand(time(0));
    insertNode();
    insertNode();

    struct Singleton *temp = instance->next;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    return 0;
}