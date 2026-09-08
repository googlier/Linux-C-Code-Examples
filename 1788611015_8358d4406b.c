#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    int id;
    char name[MAX_LEN];
} Employee;

typedef struct {
    int size;
    Employee* employees;
} EmployeeList;

Employee* create_employee(int id, char* name) {
    Employee* emp = (Employee*)malloc(sizeof(Employee));
    emp->id = id;
    strcpy(emp->name, name);
    return emp;
}

EmployeeList* create_employee_list() {
    EmployeeList* list = (EmployeeList*)malloc(sizeof(EmployeeList));
    list->size = 0;
    list->employees = NULL;
    return list;
}

void add_employee(EmployeeList* list, Employee* emp) {
    list->size++;
    list->employees = (Employee*)realloc(list->employees, list->size * sizeof(Employee));
    list->employees[list->size - 1] = *emp;
}

void print_employee_list(EmployeeList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("ID: %d, Name: %s\n", list->employees[i].id, list->employees[i].name);
    }
}

void free_employee_list(EmployeeList* list) {
    free(list->employees);
    free(list);
}

int main() {
    EmployeeList* list = create_employee_list();
    add_employee(list, create_employee(1, "Alice"));
    add_employee(list, create_employee(2, "Bob"));
    add_employee(list, create_employee(3, "Charlie"));
    print_employee_list(list);
    free_employee_list(list);
    return 0;
}