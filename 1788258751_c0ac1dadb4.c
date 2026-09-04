#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} NumberNode;

typedef struct NumberNode* NumberNodePtr;

NumberNodePtr createNode(int num) {
    NumberNodePtr newNode = (NumberNodePtr)malloc(sizeof(NumberNode));
    newNode->number = num;
    return newNode;
}

void insertNode(NumberNodePtr *head, int num) {
    NumberNodePtr newNode = createNode(num);
    if (*head == NULL) {
        *head = newNode;
    } else {
        NumberNodePtr temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

int searchNode(NumberNodePtr head, int key) {
    NumberNodePtr temp = head;
    while (temp != NULL) {
        if (temp->number == key) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

void freeList(NumberNodePtr *head) {
    NumberNodePtr temp;
    while (*head != NULL) {
        temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}

int main() {
    srand(time(NULL));
    NumberNodePtr head = NULL;

    for (int i = 0; i < MAX_NUM; i++) {
        insertNode(&head, rand() % MAX_NUM);
    }

    int key = rand() % MAX_NUM;
    int result = searchNode(head, key);

    if (result) {
        printf("Number %d found in the list.\n", key);
    } else {
        printf("Number %d not found in the list.\n", key);
    }

    freeList(&head);

    return 0;
}