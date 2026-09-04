#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[MAX];
} Employee;

typedef struct {
    Employee *employees;
    int count;
} Team;

void addEmployee(Team *team, Employee *employee) {
    team->employees = realloc(team->employees, (team->count + 1) * sizeof(Employee));
    team->employees[team->count++] = *employee;
}

void printEmployees(Team *team) {
    for (int i = 0; i < team->count; i++) {
        printf("ID: %d, Name: %s\n", team->employees[i].id, team->employees[i].name);
    }
}

int main() {
    Team team;
    team.employees = NULL;
    team.count = 0;

    Employee emp1 = {1, "Alice"};
    Employee emp2 = {2, "Bob"};

    addEmployee(&team, &emp1);
    addEmployee(&team, &emp2);

    printEmployees(&team);

    free(team.employees);
    return 0;
}