#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    int age;
} Person;

typedef struct {
    Person *people;
    int size;
    int capacity;
} Group;

void initGroup(Group *group) {
    group->people = NULL;
    group->size = 0;
    group->capacity = 0;
}

void addPerson(Group *group, Person *person) {
    if (group->size >= group->capacity) {
        group->capacity = (group->capacity == 0) ? 1 : group->capacity * 2;
        group->people = realloc(group->people, group->capacity * sizeof(Person));
    }
    memcpy(&group->people[group->size], person, sizeof(Person));
    group->size++;
}

void printGroup(Group *group) {
    for (int i = 0; i < group->size; i++) {
        printf("Name: %s, Age: %d\n", group->people[i].name, group->people[i].age);
    }
}

void destroyGroup(Group *group) {
    free(group->people);
    group->people = NULL;
    group->size = 0;
    group->capacity = 0;
}

int main() {
    Group group;
    initGroup(&group);

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};

    addPerson(&group, &person1);
    addPerson(&group, &person2);

    printGroup(&group);

    destroyGroup(&group);

    return 0;
}