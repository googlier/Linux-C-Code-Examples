#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

Node* create_node(Data data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void insert_node(Node** head, Data data) {
    Node* new_node = create_node(data);
    new_node->next = *head;
    *head = new_node;
}

void display_list(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

void free_list(Node* head) {
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    srand(time(NULL));
    Node* head = NULL;

    for (int i = 0; i < 10; i++) {
        Data data = {rand() % MAX_NUM};
        insert_node(&head, data);
    }

    display_list(head);
    free_list(head);

    return 0;
}