#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[50];
} Employee;

void printEmployee(Employee *emp) {
    printf("Employee ID: %d, Name: %s\n", emp->id, emp->name);
}

void *cloneEmployee(void *obj) {
    Employee *emp = (Employee *)obj;
    Employee *clone = (Employee *)malloc(sizeof(Employee));
    clone->id = emp->id;
    strcpy(clone->name, emp->name);
    return clone;
}

int main() {
    srand(time(0));
    Employee emp = {rand() % 1000, "John Doe"};
    Employee *clone = (Employee *)cloneEmployee(&emp);
    printEmployee(&emp);
    printEmployee(clone);
    free(clone);
    return 0;
}