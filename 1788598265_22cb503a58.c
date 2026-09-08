#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char *data;
    int length;
} String;

String create_string(const char *str) {
    String s;
    s.data = strdup(str);
    s.length = strlen(str);
    return s;
}

void free_string(String *s) {
    free(s->data);
}

typedef struct Node {
    String value;
    struct Node *next;
} Node;

Node *create_node(String value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->next = NULL;
    return node;
}

void free_node(Node *node) {
    free_string(&node->value);
    free(node);
}

typedef struct {
    Node *head;
    Node *tail;
} LinkedList;

void init_list(LinkedList *list) {
    list->head = NULL;
    list->tail = NULL;
}

void append(LinkedList *list, String value) {
    Node *new_node = create_node(value);
    if (list->head == NULL) {
        list->head = list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
}

void free_list(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;
        free_node(current);
        current = next;
    }
    list->head = list->tail = NULL;
}

void print_list(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%s\n", current->value.data);
        current = current->next;
    }
}

int main() {
    LinkedList list;
    init_list(&list);

    String s1 = create_string("Hello");
    String s2 = create_string("World");
    String s3 = create_string("!");

    append(&list, s1);
    append(&list, s2);
    append(&list, s3);

    print_list(&list);

    free_string(&s1);
    free_string(&s2);
    free_string(&s3);
    free_list(&list);

    return 0;
}