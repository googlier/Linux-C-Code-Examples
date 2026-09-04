#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100

typedef struct {
    char name[50];
    int age;
} Student;

typedef struct {
    Student *students;
    int count;
} StudentGroup;

StudentGroup createStudentGroup(int count) {
    StudentGroup group;
    group.students = (Student *)malloc(count * sizeof(Student));
    group.count = count;
    return group;
}

void addStudent(StudentGroup *group, const char *name, int age) {
    if (group->count > 0) {
        strcpy(group->students[0].name, name);
        group->students[0].age = age;
        group->count--;
    }
}

void printStudentGroup(const StudentGroup *group) {
    printf("Student Group:\n");
    for (int i = 0; i < MAX_STUDENTS - group->count; i++) {
        printf("Name: %s, Age: %d\n", group->students[i].name, group->students[i].age);
    }
}

int main() {
    StudentGroup group = createStudentGroup(3);
    addStudent(&group, "Alice", 20);
    addStudent(&group, "Bob", 22);
    addStudent(&group, "Charlie", 21);
    printStudentGroup(&group);
    free(group.students);
    return 0;
}