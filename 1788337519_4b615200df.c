#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
} Person;

typedef struct {
    Person person;
    void (*display)(Person);
} Employee;

void displayEmployee(Person person) {
    printf("Name: %s, Age: %d\n", person.name, person.age);
}

Employee* createEmployee(const char* name, int age) {
    Employee* emp = (Employee*)malloc(sizeof(Employee));
    strcpy(emp->person.name, name);
    emp->person.age = age;
    emp->display = displayEmployee;
    return emp;
}

void freeEmployee(Employee* emp) {
    free(emp);
}

int main() {
    srand(time(NULL));
    int age = rand() % 30 + 20;
    const char* name = "John Doe";
    Employee* emp = createEmployee(name, age);
    emp->display(emp->person);
    freeEmployee(emp);
    return 0;
}