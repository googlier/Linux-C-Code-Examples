#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    int age;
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

void add_person(Group* group, Person person, int index) {
    if (index >= 0 && index < group->count) {
        group->people[index] = person;
    }
}

void print_group(Group* group) {
    for (int i = 0; i < group->count; i++) {
        printf("Name: %s, Age: %d\n", group->people[i].name, group->people[i].age);
    }
}

int main() {
    srand(time(NULL));
    Group* group = create_group(5);
    Person person1 = {"Alice", rand() % 30 + 20};
    Person person2 = {"Bob", rand() % 30 + 20};
    Person person3 = {"Charlie", rand() % 30 + 20};
    Person person4 = {"David", rand() % 30 + 20};
    Person person5 = {"Eve", rand() % 30 + 20};

    add_person(group, person1, 0);
    add_person(group, person2, 1);
    add_person(group, person3, 2);
    add_person(group, person4, 3);
    add_person(group, person5, 4);

    print_group(group);

    free(group->people);
    free(group);

    return 0;
}