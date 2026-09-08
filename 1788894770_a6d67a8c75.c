#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROBLEMS 10
#define MAX_LINES 50
#define MAX_LENGTH 100

typedef struct {
    char name[MAX_LENGTH];
    char description[MAX_LENGTH];
} Problem;

typedef struct {
    char name[MAX_LENGTH];
    void (*execute)(void);
} DesignPattern;

Problem generateRandomProblem() {
    Problem problems[MAX_PROBLEMS] = {
        {"Implement a stack using linked list", "Create a stack data structure using linked list in C"},
        {"Reverse a linked list", "Write a function to reverse a linked list in C"},
        {"Implement a queue using arrays", "Create a queue data structure using arrays in C"},
        {"Sort an array using bubble sort", "Write a function to sort an array using bubble sort in C"},
        {"Implement a binary search tree", "Create a binary search tree data structure in C"},
        {"Find the maximum depth of a binary tree", "Write a function to find the maximum depth of a binary tree in C"},
        {"Implement a hash table", "Create a hash table data structure in C"},
        {"Find the longest common subsequence", "Write a function to find the longest common subsequence in C"},
        {"Implement a bubble sort with recursion", "Create a recursive function to sort an array using bubble sort in C"},
        {"Implement a stack with dynamic resizing", "Create a stack data structure with dynamic resizing in C"}
    };

    srand(time(NULL));
    int index = rand() % MAX_PROBLEMS;
    return problems[index];
}

void designPattern1() {
    printf("Design Pattern 1: Singleton Pattern\n");
    printf("Ensure a class has only one instance and provide a global point of access to it\n");
}

void designPattern2() {
    printf("Design Pattern 2: Observer Pattern\n");
    printf("Define a one-to-many dependency between objects so that when one object changes state, all its dependents are notified and updated automatically\n");
}

void designPattern3() {
    printf("Design Pattern 3: Factory Pattern\n");
    printf("Provide an interface for creating objects in a superclass, but let subclasses decide which class to instantiate\n");
}

void executeRandomDesignPattern() {
    DesignPattern patterns[3] = {
        {"Singleton Pattern", designPattern1},
        {"Observer Pattern", designPattern2},
        {"Factory Pattern", designPattern3}
    };

    srand(time(NULL));
    int index = rand() % 3;
    patterns[index].execute();
}

int main() {
    Problem problem = generateRandomProblem();
    executeRandomDesignPattern();
    printf("Problem: %s\nDescription: %s\n", problem.name, problem.description);
    return 0;
}