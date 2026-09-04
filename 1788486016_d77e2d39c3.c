#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Employee;

typedef struct {
    Employee *employees;
    int count;
} Team;

Team* create_team() {
    Team *team = (Team*)malloc(sizeof(Team));
    team->employees = (Employee*)malloc(10 * sizeof(Employee));
    team->count = 0;
    return team;
}

void add_employee(Team *team, int id, char *name) {
    if (team->count < 10) {
        team->employees[team->count].id = id;
        strcpy(team->employees[team->count].name, name);
        team->count++;
    }
}

void display_team(Team *team) {
    for (int i = 0; i < team->count; i++) {
        printf("Employee ID: %d, Name: %s\n", team->employees[i].id, team->employees[i].name);
    }
}

void destroy_team(Team *team) {
    free(team->employees);
    free(team);
}

int main() {
    srand(time(0));
    Team *team = create_team();
    for (int i = 0; i < 5; i++) {
        add_employee(team, rand() % 100, "Employee");
    }
    display_team(team);
    destroy_team(team);
    return 0;
}