#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int age;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} Class;

void add_student(Class *class, char *name, int age) {
    if (class->count < MAX_STUDENTS) {
        strcpy(class->students[class->count].name, name);
        class->students[class->count].age = age;
        class->count++;
    }
}

void print_class(Class *class) {
    for (int i = 0; i < class->count; i++) {
        printf("Student %d: Name = %s, Age = %d\n", i + 1, class->students[i].name, class->students[i].age);
    }
}

int main() {
    Class my_class;
    my_class.count = 0;

    add_student(&my_class, "Alice", 20);
    add_student(&my_class, "Bob", 22);
    add_student(&my_class, "Charlie", 21);

    print_class(&my_class);

    return 0;
}