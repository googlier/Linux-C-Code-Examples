#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_USERS 100

typedef struct {
    int id;
    char name[50];
} User;

typedef struct {
    User users[MAX_USERS];
    int count;
} UserManager;

UserManager* userManager = NULL;

UserManager* getUserManager() {
    if (userManager == NULL) {
        userManager = (UserManager*)malloc(sizeof(UserManager));
        userManager->count = 0;
    }
    return userManager;
}

void addUser(int id, char* name) {
    UserManager* um = getUserManager();
    if (um->count < MAX_USERS) {
        um->users[um->count].id = id;
        strcpy(um->users[um->count].name, name);
        um->count++;
    }
}

void printUsers() {
    UserManager* um = getUserManager();
    for (int i = 0; i < um->count; i++) {
        printf("ID: %d, Name: %s\n", um->users[i].id, um->users[i].name);
    }
}

int main() {
    addUser(1, "Alice");
    addUser(2, "Bob");
    printUsers();
    return 0;
}