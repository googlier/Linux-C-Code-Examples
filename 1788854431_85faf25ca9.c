#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    size_t length;
} String;

String create_string(const char *s) {
    String str;
    str.data = strdup(s);
    str.length = strlen(s);
    return str;
}

void free_string(String *str) {
    free(str->data);
    str->data = NULL;
    str->length = 0;
}

void print_string(String *str) {
    printf("%.*s\n", (int)str->length, str->data);
}

typedef struct Node {
    String data;
    struct Node *next;
} Node;

Node* create_node(String data) {
    Node *node = (Node*)malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void free_node(Node *node) {
    free_string(&node->data);
    free(node);
}

void print_list(Node *head) {
    Node *current = head;
    while (current != NULL) {
        print_string(&current->data);
        current = current->next;
    }
}

void append_node(Node **head, String data) {
    Node *new_node = create_node(data);
    if (*head == NULL) {
        *head = new_node;
    } else {
        Node *current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

int main() {
    Node *head = NULL;
    append_node(&head, create_string("Hello"));
    append_node(&head, create_string("World"));
    print_list(head);
    Node *current = head;
    while (current != NULL) {
        Node *next = current->next;
        free_node(current);
        current = next;
    }
    return 0;
}