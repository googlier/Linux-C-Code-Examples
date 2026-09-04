#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char* name;
    int age;
} Person;

typedef struct {
    Person* people;
    int count;
} Group;

typedef struct {
    int size;
    int capacity;
    Person** elements;
} Vector;

void vector_init(Vector* vector, int initial_capacity) {
    vector->size = 0;
    vector->capacity = initial_capacity;
    vector->elements = (Person**)malloc(initial_capacity * sizeof(Person*));
}

void vector_add(Vector* vector, Person* person) {
    if (vector->size == vector->capacity) {
        vector->capacity *= 2;
        vector->elements = (Person**)realloc(vector->elements, vector->capacity * sizeof(Person*));
    }
    vector->elements[vector->size++] = person;
}

void group_add_person(Group* group, Person* person) {
    vector_add((Vector*)group, person);
}

void print_group(Group* group) {
    for (int i = 0; i < group->count; i++) {
        printf("Name: %s, Age: %d\n", group->people[i]->name, group->people[i]->age);
    }
}

int main() {
    Group group;
    group.count = 0;

    Person person1 = {"Alice", 30};
    Person person2 = {"Bob", 25};

    group_add_person(&group, &person1);
    group_add_person(&group, &person2);

    print_group(&group);

    for (int i = 0; i < group.count; i++) {
        free(group.people[i]);
    }
    free(group.people);

    return 0;
}