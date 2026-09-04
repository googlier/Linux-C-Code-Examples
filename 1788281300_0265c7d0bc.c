#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Employee;

typedef struct {
    Employee** employees;
    int size;
} Team;

Team* create_team() {
    Team* team = (Team*)malloc(sizeof(Team));
    team->employees = NULL;
    team->size = 0;
    return team;
}

void add_employee(Team* team, Employee* employee) {
    team->employees = (Employee**)realloc(team->employees, (team->size + 1) * sizeof(Employee*));
    team->employees[team->size++] = employee;
}

void print_team(Team* team) {
    for (int i = 0; i < team->size; i++) {
        printf("Employee ID: %d, Name: %s\n", team->employees[i]->id, team->employees[i]->name);
    }
}

void free_team(Team* team) {
    for (int i = 0; i < team->size; i++) {
        free(team->employees[i]);
    }
    free(team->employees);
    free(team);
}

int main() {
    Team* team = create_team();

    Employee* emp1 = (Employee*)malloc(sizeof(Employee));
    emp1->id = 1;
    strcpy(emp1->name, "Alice");

    Employee* emp2 = (Employee*)malloc(sizeof(Employee));
    emp2->id = 2;
    strcpy(emp2->name, "Bob");

    add_employee(team, emp1);
    add_employee(team, emp2);

    print_team(team);

    free_team(team);

    return 0;
}