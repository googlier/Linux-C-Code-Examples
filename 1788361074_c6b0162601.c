#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
} Employee;

typedef struct {
    Employee* employees;
    int size;
} EmployeeList;

typedef struct {
    EmployeeList list;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.list.employees = (Employee*)malloc(sizeof(Employee) * 10);
        instance.list.size = 0;
        initialized = 1;
    }
    return &instance;
}

void addEmployee(Employee* emp) {
    Singleton* singleton = getSingleton();
    if (singleton->list.size < 10) {
        singleton->list.employees[singleton->list.size] = *emp;
        singleton->list.size++;
    }
}

void printEmployees() {
    Singleton* singleton = getSingleton();
    for (int i = 0; i < singleton->list.size; i++) {
        printf("ID: %d, Name: %s\n", singleton->list.employees[i].id, singleton->list.employees[i].name);
    }
}

int main() {
    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};
    Employee emp3 = {3, "Charlie"};

    addEmployee(&emp1);
    addEmployee(&emp2);
    addEmployee(&emp3);

    printEmployees();

    return 0;
}