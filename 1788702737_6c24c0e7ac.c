#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Employee;

typedef struct {
    Employee** employees;
    int count;
    int capacity;
} EmployeeList;

Employee* create_employee(int id, const char* name) {
    Employee* emp = (Employee*)malloc(sizeof(Employee));
    emp->id = id;
    strcpy(emp->name, name);
    return emp;
}

EmployeeList* create_employee_list() {
    EmployeeList* list = (EmployeeList*)malloc(sizeof(EmployeeList));
    list->employees = (Employee**)malloc(10 * sizeof(Employee*));
    list->count = 0;
    list->capacity = 10;
    return list;
}

void add_employee(EmployeeList* list, Employee* emp) {
    if (list->count == list->capacity) {
        list->capacity *= 2;
        list->employees = (Employee**)realloc(list->employees, list->capacity * sizeof(Employee*));
    }
    list->employees[list->count++] = emp;
}

void free_employee(Employee* emp) {
    free(emp);
}

void free_employee_list(EmployeeList* list) {
    for (int i = 0; i < list->count; i++) {
        free_employee(list->employees[i]);
    }
    free(list->employees);
    free(list);
}

int main() {
    srand(time(NULL));
    EmployeeList* list = create_employee_list();

    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        char name[20];
        snprintf(name, sizeof(name), "Emp%d", id);
        Employee* emp = create_employee(id, name);
        add_employee(list, emp);
    }

    printf("Employees:\n");
    for (int i = 0; i < list->count; i++) {
        printf("ID: %d, Name: %s\n", list->employees[i]->id, list->employees[i]->name);
    }

    free_employee_list(list);
    return 0;
}