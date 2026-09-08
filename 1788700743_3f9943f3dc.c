#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

typedef struct {
    char *name;
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
} Group;

void* CreatePerson(void* data) {
    Person* person = (Person*)malloc(sizeof(Person));
    if (person != NULL) {
        strcpy(person->name, ((Person*)data)->name);
        person->age = ((Person*)data)->age;
    }
    return person;
}

void FreePerson(void* data) {
    Person* person = (Person*)data;
    if (person != NULL) {
        free(person->name);
        free(person);
    }
}

Group* CreateGroup(int size) {
    Group* group = (Group*)malloc(sizeof(Group));
    if (group != NULL) {
        group->people = (Person*)malloc(size * sizeof(Person));
        if (group->people == NULL) {
            free(group);
            return NULL;
        }
        group->count = size;
    }
    return group;
}

void FreeGroup(Group* group) {
    if (group != NULL) {
        for (int i = 0; i < group->count; i++) {
            FreePerson(&group->people[i]);
        }
        free(group->people);
        free(group);
    }
}

void AddPerson(Group* group, Person* person) {
    for (int i = 0; i < group->count; i++) {
        if (group->people[i].name == NULL) {
            group->people[i] = *person;
            return;
        }
    }
}

void PrintGroup(Group* group) {
    for (int i = 0; i < group->count; i++) {
        if (group->people[i].name != NULL) {
            printf("Name: %s, Age: %d\n", group->people[i].name, group->people[i].age);
        }
    }
}

int main() {
    srand(time(NULL));
    Group* group = CreateGroup(5);
    Person* person1 = (Person*)malloc(sizeof(Person));
    person1->name = (char*)malloc(MAX_LENGTH * sizeof(char));
    strcpy(person1->name, "John");
    person1->age = 30;
    AddPerson(group, person1);

    Person* person2 = (Person*)malloc(sizeof(Person));
    person2->name = (char*)malloc(MAX_LENGTH * sizeof(char));
    strcpy(person2->name, "Jane");
    person2->age = 25;
    AddPerson(group, person2);

    PrintGroup(group);

    FreePerson(person1);
    FreePerson(person2);
    FreeGroup(group);

    return 0;
}