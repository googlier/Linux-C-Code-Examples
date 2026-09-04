#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

typedef struct {
    int value;
} Data;

void display(Data* data) {
    printf("Data value: %d\n", data->value);
}

typedef struct Node {
    Data* data;
    struct Node* next;
} Node;

Node* create_node(Data* data) {
    Node* node = my_malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void insert_at_head(Node** head, Data* data) {
    Node* new_node = create_node(data);
    new_node->next = *head;
    *head = new_node;
}

void free_list(Node** head) {
    Node* current = *head;
    while (current) {
        Node* next = current->next;
        free(current->data);
        free(current);
        current = next;
    }
    *head = NULL;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Data data = {value};

    Node* head = NULL;
    insert_at_head(&head, &data);
    display(head->data);

    free_list(&head);
    return 0;
}