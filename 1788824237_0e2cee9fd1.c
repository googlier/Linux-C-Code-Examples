#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_STUDENTS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

typedef struct Node {
    Student data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, Student student) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = student;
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

void print_students(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("Name: %s, Score: %d\n", temp->data.name, temp->data.score);
        temp = temp->next;
    }
}

int main() {
    LinkedList students;
    students.head = NULL;

    Student student1 = {"Alice", 85};
    Student student2 = {"Bob", 92};
    Student student3 = {"Charlie", 78};

    append(&students, student1);
    append(&students, student2);
    append(&students, student3);

    print_students(&students);

    return 0;
}