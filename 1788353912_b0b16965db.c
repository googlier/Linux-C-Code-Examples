#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
} Employee;

typedef struct {
    Employee** employees;
    int size;
    int capacity;
} EmployeeList;

void initEmployeeList(EmployeeList* list) {
    list->employees = NULL;
    list->size = 0;
    list->capacity = 0;
}

void addEmployee(EmployeeList* list, Employee* employee) {
    if (list->size == list->capacity) {
        list->capacity = (list->capacity == 0) ? 1 : list->capacity * 2;
        list->employees = (Employee**)realloc(list->employees, list->capacity * sizeof(Employee*));
    }
    list->employees[list->size++] = employee;
}

void removeEmployee(EmployeeList* list, int id) {
    for (int i = 0; i < list->size; i++) {
        if (list->employees[i]->id == id) {
            free(list->employees[i]);
            for (int j = i; j < list->size - 1; j++) {
                list->employees[j] = list->employees[j + 1];
            }
            list->size--;
            break;
        }
    }
}

void printEmployees(EmployeeList* list) {
    for (int i = 0; i < list->size; i++) {
        printf("ID: %d, Name: %s\n", list->employees[i]->id, list->employees[i]->name);
    }
}

int main() {
    EmployeeList empList;
    initEmployeeList(&empList);

    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};

    addEmployee(&empList, &emp1);
    addEmployee(&empList, &emp2);

    printEmployees(&empList);

    removeEmployee(&empList, 1);

    printEmployees(&empList);

    free(empList.employees);

    return 0;
}