#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    return malloc(size);
}

void deallocate_memory(void* ptr) {
    free(ptr);
}

typedef struct node {
    int data;
    struct node* next;
} Node;

Node* create_node(int data) {
    Node* new_node = allocate_memory(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

void insert_node(Node** head, int data) {
    Node* new_node = create_node(data);
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void print_list(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        insert_node(&head, rand() % 100);
    }
    print_list(head);
    Node* temp = head;
    while (temp != NULL) {
        Node* next = temp->next;
        deallocate_memory(temp);
        temp = next;
    }
    return 0;
}