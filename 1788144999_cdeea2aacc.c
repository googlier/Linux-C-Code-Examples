```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} Person;

typedef struct {
    Person *person;
    int size;
} PeopleGroup;

void addPerson(PeopleGroup *group, Person p) {
    if (group->size >= MAX_NAME_LEN) return;
    group->person[group->size++] = p;
}

void displayGroup(PeopleGroup *group) {
    for (int i = 0; i < group->size; i++) {
        printf("Name: %s, Age: %d\n", group->person[i].name, group->person[i].age);
    }
}

int main() {
    PeopleGroup group = {NULL, 0};
    Person p1 = {"Alice", 30};
    Person p2 = {"Bob", 25};

    addPerson(&group, p1);
    addPerson(&group, p2);

    displayGroup(&group);

    free(group.person);
    return 0;
}
```