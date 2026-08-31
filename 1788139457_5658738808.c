```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Employee;

typedef struct {
    Employee* employees;
    int count;
} EmployeeList;

void insertEmployee(EmployeeList* list, Employee emp) {
    list->employees = realloc(list->employees, (list->count + 1) * sizeof(Employee));
    list->employees[list->count++] = emp;
}

void printEmployees(EmployeeList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("ID: %d, Name: %s\n", list->employees[i].id, list->employees[i].name);
    }
}

int main() {
    EmployeeList empList = { NULL, 0 };

    Employee emp1 = { 1, "Alice" };
    Employee emp2 = { 2, "Bob" };
    Employee emp3 = { 3, "Charlie" };

    insertEmployee(&empList, emp1);
    insertEmployee(&empList, emp2);
    insertEmployee(&empList, emp3);

    printEmployees(&empList);

    free(empList.employees);
    return 0;
}
```