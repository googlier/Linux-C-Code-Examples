#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
} Person;

typedef struct {
    Person** people;
    int count;
} PeopleGroup;

PeopleGroup* createPeopleGroup(int count) {
    PeopleGroup* group = (PeopleGroup*)malloc(sizeof(PeopleGroup));
    group->people = (Person**)malloc(count * sizeof(Person*));
    group->count = count;
    for (int i = 0; i < count; i++) {
        group->people[i] = (Person*)malloc(sizeof(Person));
    }
    return group;
}

void destroyPeopleGroup(PeopleGroup* group) {
    for (int i = 0; i < group->count; i++) {
        free(group->people[i]);
    }
    free(group->people);
    free(group);
}

void addPerson(PeopleGroup* group, int id, const char* name, int age) {
    if (group->count > 0) {
        group->people[group->count - 1]->id = id;
        strncpy(group->people[group->count - 1]->name, name, 50);
        group->people[group->count - 1]->age = age;
    }
}

void printPeopleGroup(PeopleGroup* group) {
    for (int i = 0; i < group->count; i++) {
        printf("ID: %d, Name: %s, Age: %d\n", group->people[i]->id, group->people[i]->name, group->people[i]->age);
    }
}

int main() {
    int count = 3;
    PeopleGroup* group = createPeopleGroup(count);
    addPerson(group, 1, "Alice", 30);
    addPerson(group, 2, "Bob", 25);
    addPerson(group, 3, "Charlie", 35);
    printPeopleGroup(group);
    destroyPeopleGroup(group);
    return 0;
}