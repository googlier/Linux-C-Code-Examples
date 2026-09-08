#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
} Group;

Group* create_group() {
    Group *group = (Group*)malloc(sizeof(Group));
    group->people = NULL;
    group->count = 0;
    return group;
}

void add_person(Group *group, Person *person) {
    group->people = (Person*)realloc(group->people, (group->count + 1) * sizeof(Person));
    group->people[group->count++] = *person;
}

void print_group(Group *group) {
    printf("Group Members:\n");
    for (int i = 0; i < group->count; i++) {
        printf("%s, %d\n", group->people[i].name, group->people[i].age);
    }
}

void free_group(Group *group) {
    for (int i = 0; i < group->count; i++) {
        free(group->people[i].name);
    }
    free(group->people);
    free(group);
}

int main() {
    Group *group = create_group();
    Person person1 = {"Alice", 25};
    Person person2 = {"Bob", 30};
    Person person3 = {"Charlie", 35};

    add_person(group, &person1);
    add_person(group, &person2);
    add_person(group, &person3);

    print_group(group);

    free_group(group);

    return 0;
}