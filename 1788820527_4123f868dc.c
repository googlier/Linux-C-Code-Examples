#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

void printPerson(Person *p) {
    printf("Name: %s, Age: %d\n", p->name, p->age);
}

typedef struct {
    Person *people;
    int count;
} PersonList;

void addPerson(PersonList *list, Person *p) {
    list->people[list->count] = *p;
    list->count++;
}

void printPersonList(PersonList *list) {
    for (int i = 0; i < list->count; i++) {
        printPerson(&list->people[i]);
    }
}

int main() {
    PersonList list = {NULL, 0};
    list.people = (Person *)malloc(sizeof(Person) * 3);

    Person p1 = {"Alice", 30};
    Person p2 = {"Bob", 25};
    Person p3 = {"Charlie", 35};

    addPerson(&list, &p1);
    addPerson(&list, &p2);
    addPerson(&list, &p3);

    printPersonList(&list);

    free(list.people);

    return 0;
}