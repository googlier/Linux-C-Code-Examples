#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Employee;

Employee* createEmployee(int id, const char* name) {
    Employee* emp = (Employee*)malloc(sizeof(Employee));
    emp->id = id;
    strcpy(emp->name, name);
    return emp;
}

void displayEmployee(Employee* emp) {
    printf("Employee ID: %d, Name: %s\n", emp->id, emp->name);
}

int main() {
    srand(time(NULL));
    int empId = rand() % 100 + 1;
    char empName[20];
    sprintf(empName, "Employee%d", empId);
    Employee* employee = createEmployee(empId, empName);
    displayEmployee(employee);
    free(employee);
    return 0;
}