#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[50];
} Employee;

typedef struct {
    int size;
    Employee employees[MAX_SIZE];
} EmployeeList;

EmployeeList* create_employee_list() {
    EmployeeList* list = (EmployeeList*)malloc(sizeof(EmployeeList));
    list->size = 0;
    return list;
}

void add_employee(EmployeeList* list, Employee* employee) {
    if (list->size < MAX_SIZE) {
        list->employees[list->size++] = *employee;
    }
}

void display_employees(EmployeeList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("ID: %d, Name: %s\n", list->employees[i].id, list->employees[i].name);
    }
}

int main() {
    srand(time(NULL));

    EmployeeList* employee_list = create_employee_list();

    for (int i = 0; i < 10; i++) {
        Employee employee;
        employee.id = i + 1;
        snprintf(employee.name, sizeof(employee.name), "Employee%d", i + 1);
        add_employee(employee_list, &employee);
    }

    display_employees(employee_list);

    free(employee_list);

    return 0;
}