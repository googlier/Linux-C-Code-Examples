#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
} Person;

typedef struct {
    Person *person;
    int age;
} Employee;

void printEmployeeInfo(Employee *emp) {
    printf("Name: %s, Age: %d\n", emp->person->name, emp->age);
}

int main() {
    Person person = {"John Doe"};
    Employee employee = {&person, 30};
    printEmployeeInfo(&employee);
    return 0;
}