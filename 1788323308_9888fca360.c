#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int id;
} Person;

typedef struct {
    Person *people;
    int count;
} Group;

void addPerson(Group *group, const char *name, int id) {
    group->people = realloc(group->people, (group->count + 1) * sizeof(Person));
    strncpy(group->people[group->count].name, name, MAX_NAME_LENGTH);
    group->people[group->count].id = id;
    group->count++;
}

void printGroup(Group *group) {
    for (int i = 0; i < group->count; i++) {
        printf("ID: %d, Name: %s\n", group->people[i].id, group->people[i].name);
    }
}

int main() {
    Group myGroup = {0};
    addPerson(&myGroup, "Alice", 1);
    addPerson(&myGroup, "Bob", 2);
    addPerson(&myGroup, "Charlie", 3);
    printGroup(&myGroup);
    return 0;
}