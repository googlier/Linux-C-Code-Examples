#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int id;
    char name[MAX_LEN];
} Employee;

typedef struct {
    Employee *employees;
    int count;
} EmployeeList;

void initEmployeeList(EmployeeList *list, int count) {
    list->employees = (Employee*)malloc(count * sizeof(Employee));
    list->count = count;
}

void addEmployee(EmployeeList *list, int id, const char *name) {
    if (list->count > 0) {
        strcpy(list->employees[id].name, name);
        list->employees[id].id = id;
    }
}

void printEmployee(Employee *emp) {
    printf("ID: %d, Name: %s\n", emp->id, emp->name);
}

void printEmployeeList(EmployeeList *list) {
    for (int i = 0; i < list->count; i++) {
        printEmployee(&list->employees[i]);
    }
}

void destroyEmployeeList(EmployeeList *list) {
    free(list->employees);
}

int main() {
    srand(time(NULL));
    int count = rand() % 10 + 1;
    EmployeeList list;
    initEmployeeList(&list, count);

    for (int i = 0; i < count; i++) {
        char name[MAX_LEN];
        snprintf(name, sizeof(name), "Employee%d", i + 1);
        addEmployee(&list, i, name);
    }

    printEmployeeList(&list);

    destroyEmployeeList(&list);
    return 0;
}