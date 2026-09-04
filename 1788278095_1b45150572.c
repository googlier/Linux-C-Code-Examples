#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person **people;
    int count;
    int capacity;
} PeopleList;

PeopleList* create_people_list() {
    PeopleList *list = (PeopleList*)malloc(sizeof(PeopleList));
    list->people = NULL;
    list->count = 0;
    list->capacity = 0;
    return list;
}

void add_person(PeopleList *list, Person *person) {
    if (list->count == list->capacity) {
        list->capacity = (list->capacity == 0) ? 1 : list->capacity * 2;
        list->people = (Person**)realloc(list->people, list->capacity * sizeof(Person*));
    }
    list->people[list->count++] = person;
}

void free_people_list(PeopleList *list) {
    for (int i = 0; i < list->count; i++) {
        free(list->people[i]);
    }
    free(list->people);
    free(list);
}

int main() {
    PeopleList *list = create_people_list();

    Person *person1 = (Person*)malloc(sizeof(Person));
    strcpy(person1->name, "Alice");
    person1->age = 30;
    add_person(list, person1);

    Person *person2 = (Person*)malloc(sizeof(Person));
    strcpy(person2->name, "Bob");
    person2->age = 25;
    add_person(list, person2);

    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d\n", list->people[i]->name, list->people[i]->age);
    }

    free_people_list(list);

    return 0;
}