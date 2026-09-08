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
    Employee **employees;
    int size;
    int capacity;
} EmployeePool;

void initPool(EmployeePool *pool, int capacity) {
    pool->employees = (Employee **)malloc(capacity * sizeof(Employee *));
    pool->size = 0;
    pool->capacity = capacity;
}

void addEmployee(EmployeePool *pool, Employee *employee) {
    if (pool->size < pool->capacity) {
        pool->employees[pool->size++] = employee;
    }
}

void displayEmployees(EmployeePool *pool) {
    for (int i = 0; i < pool->size; i++) {
        printf("ID: %d, Name: %s\n", pool->employees[i]->id, pool->employees[i]->name);
    }
}

void freePool(EmployeePool *pool) {
    for (int i = 0; i < pool->size; i++) {
        free(pool->employees[i]);
    }
    free(pool->employees);
    free(pool);
}

int main() {
    srand(time(NULL));

    EmployeePool *pool = (EmployeePool *)malloc(sizeof(EmployeePool));
    initPool(pool, 5);

    for (int i = 0; i < 5; i++) {
        Employee *employee = (Employee *)malloc(sizeof(Employee));
        employee->id = i + 1;
        snprintf(employee->name, MAX_LEN, "Employee %d", i + 1);
        addEmployee(pool, employee);
    }

    displayEmployees(pool);

    freePool(pool);

    return 0;
}