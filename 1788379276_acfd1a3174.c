#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int age;
    char name[MAX_LEN];
} Person;

typedef struct {
    Person *people;
    int count;
} Group;

Group* create_group(int size) {
    Group *group = (Group*) malloc(sizeof(Group));
    group->people = (Person*) malloc(size * sizeof(Person));
    group->count = size;
    for (int i = 0; i < size; i++) {
        group->people[i].age = rand() % 100;
        snprintf(group->people[i].name, MAX_LEN, "Person%d", i);
    }
    return group;
}

void print_group(Group *group) {
    for (int i = 0; i < group->count; i++) {
        printf("Person %d: Name=%s, Age=%d\n", i, group->people[i].name, group->people[i].age);
    }
}

void free_group(Group *group) {
    free(group->people);
    free(group);
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 1;
    Group *group = create_group(size);
    print_group(group);
    free_group(group);
    return 0;
}