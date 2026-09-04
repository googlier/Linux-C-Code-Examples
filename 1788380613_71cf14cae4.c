#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Employee;

typedef struct {
    Employee* employees;
    int size;
    int capacity;
} EmployeeList;

void initEmployeeList(EmployeeList* list, int initialCapacity) {
    list->employees = (Employee*)malloc(initialCapacity * sizeof(Employee));
    list->size = 0;
    list->capacity = initialCapacity;
}

void addEmployee(EmployeeList* list, Employee emp) {
    if (list->size >= list->capacity) {
        list->capacity *= 2;
        list->employees = (Employee*)realloc(list->employees, list->capacity * sizeof(Employee));
    }
    list->employees[list->size++] = emp;
}

void printEmployee(Employee emp) {
    printf("ID: %d, Name: %s\n", emp.id, emp.name);
}

void printEmployeeList(EmployeeList* list) {
    for (int i = 0; i < list->size; i++) {
        printEmployee(list->employees[i]);
    }
}

int main() {
    srand(time(NULL));
    EmployeeList employees;
    initEmployeeList(&employees, 10);

    for (int i = 0; i < 15; i++) {
        Employee emp;
        emp.id = i + 1;
        snprintf(emp.name, sizeof(emp.name), "Employee%d", i + 1);
        addEmployee(&employees, emp);
    }

    printEmployeeList(&employees);

    free(employees.employees);
    return 0;
}