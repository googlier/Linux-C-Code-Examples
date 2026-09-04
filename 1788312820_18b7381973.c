#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
} Person;

typedef struct {
    Person* people;
    int count;
} Group;

Group* create_group(int size) {
    Group* group = malloc(sizeof(Group));
    group->people = malloc(size * sizeof(Person));
    group->count = size;
    return group;
}

void add_person(Group* group, const char* name) {
    if (group->count > 0) {
        group->people[group->count - 1].name = strdup(name);
    }
}

void display_group(Group* group) {
    for (int i = 0; i < group->count; i++) {
        printf("%s\n", group->people[i].name);
    }
}

void free_group(Group* group) {
    for (int i = 0; i < group->count; i++) {
        free(group->people[i].name);
    }
    free(group->people);
    free(group);
}

int main() {
    Group* group = create_group(3);
    add_person(group, "Alice");
    add_person(group, "Bob");
    add_person(group, "Charlie");
    display_group(group);
    free_group(group);
    return 0;
}