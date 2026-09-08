#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_STUDENTS 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} Class;

void add_student(Class *class, Student student) {
    if (class->count < MAX_STUDENTS) {
        class->students[class->count] = student;
        class->count++;
    } else {
        printf("Class is full\n");
    }
}

void print_class(Class *class) {
    printf("Class has %d students:\n", class->count);
    for (int i = 0; i < class->count; i++) {
        printf("Name: %s, Age: %d\n", class->students[i].name, class->students[i].age);
    }
}

int main() {
    Class class;
    class.count = 0;

    Student student1 = {"Alice", 20};
    Student student2 = {"Bob", 22};

    add_student(&class, student1);
    add_student(&class, student2);

    print_class(&class);

    return 0;
}