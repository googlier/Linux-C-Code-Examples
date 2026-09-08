#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int id;
    char name[20];
} Employee;

typedef struct {
    Employee employees[SIZE];
    int count;
} EmployeeList;

void initialize(EmployeeList *list) {
    list->count = 0;
}

void addEmployee(EmployeeList *list, int id, const char *name) {
    if (list->count < SIZE) {
        list->employees[list->count].id = id;
        strcpy(list->employees[list->count].name, name);
        list->count++;
    }
}

void printEmployees(EmployeeList *list) {
    for (int i = 0; i < list->count; i++) {
        printf("ID: %d, Name: %s\n", list->employees[i].id, list->employees[i].name);
    }
}

int main() {
    srand(time(NULL));
    EmployeeList employeeList;
    initialize(&employeeList);

    for (int i = 0; i < 10; i++) {
        addEmployee(&employeeList, rand() % 100, "Employee");
    }

    printEmployees(&employeeList);

    return 0;
}