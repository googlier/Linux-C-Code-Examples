#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
} Group;

Group* create_group(int size) {
    Group *group = malloc(sizeof(Group));
    group->people = malloc(size * sizeof(Person));
    group->count = size;
    return group;
}

void add_person(Group *group, Person person) {
    if (group->count > 0) {
        group->people[group->count - 1] = person;
        group->count--;
    }
}

void print_group(Group *group) {
    for (int i = 0; i < group->count; i++) {
        printf("Name: %s, Age: %d\n", group->people[i].name, group->people[i].age);
    }
}

int main() {
    Group *group = create_group(3);
    Person person1 = {"Alice", 25};
    Person person2 = {"Bob", 30};
    Person person3 = {"Charlie", 35};
    add_person(group, person1);
    add_person(group, person2);
    add_person(group, person3);
    print_group(group);
    free(group->people);
    free(group);
    return 0;
}