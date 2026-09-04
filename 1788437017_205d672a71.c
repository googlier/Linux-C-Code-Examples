#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Design Pattern: Singleton
static struct Node* instance = NULL;

struct Node {
    int data;
    struct Node* next;
};

struct Node* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Node*)malloc(sizeof(struct Node));
        instance->data = data;
        instance->next = NULL;
    }
    return instance;
}

void display(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = rand() % MAX_SIZE + 1;

    struct Node* head = getInstance(rand() % 100);
    for (int i = 1; i < size; i++) {
        struct Node* newNode = getInstance(rand() % 100);
        newNode->next = head;
        head = newNode;
    }

    display(head);

    return 0;
}