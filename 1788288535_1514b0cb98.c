#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
} Employee;

void printEmployee(Employee *emp) {
    printf("ID: %d, Name: %s\n", emp->id, emp->name);
}

void copyEmployee(Employee *dest, Employee *src) {
    dest->id = src->id;
    strncpy(dest->name, src->name, sizeof(dest->name));
}

int compareEmployees(Employee *emp1, Employee *emp2) {
    return emp1->id - emp2->id;
}

int main() {
    Employee e1 = {1, "John"};
    Employee e2 = {2, "Alice"};

    copyEmployee(&e1, &e2);
    printEmployee(&e1);

    Employee *empArray[2];
    empArray[0] = &e1;
    empArray[1] = &e2;

    qsort(empArray, 2, sizeof(Employee *), (int (*)(const void *, const void *))compareEmployees);

    for (int i = 0; i < 2; i++) {
        printEmployee(empArray[i]);
    }

    return 0;
}