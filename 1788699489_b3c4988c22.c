#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void shuffle(LinkedList* list) {
    srand(time(NULL));
    int length = 0;
    Node* temp = list->head;
    while (temp != NULL) {
        length++;
        temp = temp->next;
    }

    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node* current = list->head;
        Node* prev_current = NULL;
        for (int k = 0; k < i; k++) {
            prev_current = current;
            current = current->next;
        }

        Node* next_current = current->next;
        if (j == 0) {
            current->next = list->head;
            list->head = current;
            prev_current->next = next_current;
        } else {
            Node* prev_temp = NULL;
            Node* temp = list->head;
            for (int k = 0; k < j; k++) {
                prev_temp = temp;
                temp = temp->next;
            }
            current->next = temp;
            prev_current->next = next_current;
            prev_temp->next = current;
        }
    }
}

int main() {
    LinkedList list = {NULL};
    for (int i = 0; i < MAX_NUM; i++) {
        append(&list, i);
    }

    shuffle(&list);

    Node* temp = list.head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");

    return 0;
}