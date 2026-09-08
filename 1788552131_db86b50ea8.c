#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[20];
} Employee;

typedef struct {
    Employee **employees;
    int count;
    int capacity;
} EmployeePool;

EmployeePool* createPool() {
    EmployeePool *pool = (EmployeePool*)malloc(sizeof(EmployeePool));
    pool->employees = (Employee**)malloc(10 * sizeof(Employee*));
    pool->count = 0;
    pool->capacity = 10;
    return pool;
}

void addEmployee(EmployeePool *pool, Employee *emp) {
    if (pool->count >= pool->capacity) {
        pool->capacity *= 2;
        pool->employees = (Employee**)realloc(pool->employees, pool->capacity * sizeof(Employee*));
    }
    pool->employees[pool->count++] = emp;
}

Employee* getEmployeeById(EmployeePool *pool, int id) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->employees[i]->id == id) {
            return pool->employees[i];
        }
    }
    return NULL;
}

void destroyPool(EmployeePool *pool) {
    for (int i = 0; i < pool->count; i++) {
        free(pool->employees[i]);
    }
    free(pool->employees);
    free(pool);
}

int main() {
    EmployeePool *pool = createPool();
    Employee *emp1 = (Employee*)malloc(sizeof(Employee));
    emp1->id = 1;
    strcpy(emp1->name, "Alice");
    addEmployee(pool, emp1);

    Employee *emp2 = (Employee*)malloc(sizeof(Employee));
    emp2->id = 2;
    strcpy(emp2->name, "Bob");
    addEmployee(pool, emp2);

    Employee *emp = getEmployeeById(pool, 2);
    if (emp != NULL) {
        printf("Found employee: %s\n", emp->name);
    } else {
        printf("Employee not found\n");
    }

    destroyPool(pool);
    return 0;
}