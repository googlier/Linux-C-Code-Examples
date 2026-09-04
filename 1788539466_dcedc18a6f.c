#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int size;
    int* data;
} Array;

Array* create_array(int size) {
    Array* arr = (Array*)malloc(sizeof(Array));
    arr->size = size;
    arr->data = (int*)malloc(size * sizeof(int));
    return arr;
}

void populate_array(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 1000;
    }
}

void destroy_array(Array* arr) {
    free(arr->data);
    free(arr);
}

typedef struct Node {
    int value;
    struct Node* next;
} Node;

Node* create_node(int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    return node;
}

void append_to_list(Node** head, int value) {
    Node* new_node = create_node(value);
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

int count_list_nodes(Node* head) {
    int count = 0;
    Node* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

void free_list(Node* head) {
    Node* current = head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

int main() {
    Array* arr = create_array(ARRAY_SIZE);
    populate_array(arr);
    printf("Array populated with %d elements\n", arr->size);

    Node* list = NULL;
    for (int i = 0; i < arr->size; i++) {
        append_to_list(&list, arr->data[i]);
    }
    printf("Linked list created with %d nodes\n", count_list_nodes(list));

    free_list(list);
    destroy_array(arr);

    return 0;
}