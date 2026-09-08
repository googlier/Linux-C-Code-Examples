#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_STUDENTS 5

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentGroup;

void addStudent(StudentGroup *group, const char *name, int score) {
    if (group->count < MAX_STUDENTS) {
        strcpy(group->students[group->count].name, name);
        group->students[group->count].score = score;
        group->count++;
    }
}

void sortStudents(StudentGroup *group) {
    for (int i = 0; i < group->count - 1; i++) {
        for (int j = 0; j < group->count - i - 1; j++) {
            if (group->students[j].score < group->students[j + 1].score) {
                Student temp = group->students[j];
                group->students[j] = group->students[j + 1];
                group->students[j + 1] = temp;
            }
        }
    }
}

void printStudents(const StudentGroup *group) {
    for (int i = 0; i < group->count; i++) {
        printf("%s: %d\n", group->students[i].name, group->students[i].score);
    }
}

int main() {
    srand(time(NULL));
    StudentGroup group;

    for (int i = 0; i < MAX_STUDENTS; i++) {
        char name[MAX_NAME_LENGTH];
        int score = rand() % 100;
        sprintf(name, "Student%d", i + 1);
        addStudent(&group, name, score);
    }

    sortStudents(&group);
    printStudents(&group);

    return 0;
}