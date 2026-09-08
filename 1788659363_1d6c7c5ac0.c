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
    int capacity;
} PeopleList;

void initPeopleList(PeopleList* list, int capacity) {
    list->people = (Person*)malloc(capacity * sizeof(Person));
    list->count = 0;
    list->capacity = capacity;
}

void addPerson(PeopleList* list, char* name, int age) {
    if (list->count == list->capacity) {
        list->capacity *= 2;
        list->people = (Person*)realloc(list->people, list->capacity * sizeof(Person));
    }
    list->people[list->count].name = strdup(name);
    list->people[list->count].age = age;
    list->count++;
}

void printPeople(PeopleList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("Name: %s, Age: %d\n", list->people[i].name, list->people[i].age);
    }
}

void freePeopleList(PeopleList* list) {
    for (int i = 0; i < list->count; i++) {
        free(list->people[i].name);
    }
    free(list->people);
}

int main() {
    PeopleList peopleList;
    initPeopleList(&peopleList, 10);

    addPerson(&peopleList, "Alice", 30);
    addPerson(&peopleList, "Bob", 25);
    addPerson(&peopleList, "Charlie", 35);

    printPeople(&peopleList);

    freePeopleList(&peopleList);

    return 0;
}