#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_ROLES 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    int role;
} Employee;

typedef struct {
    Employee* employees;
    int size;
} Team;

void initTeam(Team* team, int size) {
    team->employees = (Employee*)malloc(size * sizeof(Employee));
    team->size = size;
}

void addEmployee(Team* team, const char* name, int role) {
    strcpy(team->employees[team->size].name, name);
    team->employees[team->size].role = role;
    team->size++;
}

void assignRoles(Team* team) {
    srand(time(NULL));
    for (int i = 0; i < team->size; i++) {
        team->employees[i].role = rand() % MAX_ROLES;
    }
}

void printTeam(Team* team) {
    for (int i = 0; i < team->size; i++) {
        printf("Employee: %s, Role: %d\n", team->employees[i].name, team->employees[i].role);
    }
}

int main() {
    Team team;
    initTeam(&team, 5);
    addEmployee(&team, "Alice", 0);
    addEmployee(&team, "Bob", 0);
    addEmployee(&team, "Charlie", 0);
    addEmployee(&team, "David", 0);
    addEmployee(&team, "Eve", 0);
    assignRoles(&team);
    printTeam(&team);
    free(team.employees);
    return 0;
}