#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 10

typedef struct {
    char username[20];
    int age;
} User;

typedef struct {
    User users[MAX_USERS];
    int count;
} UserManager;

UserManager* userManager = NULL;

UserManager* get_user_manager() {
    if (userManager == NULL) {
        userManager = (UserManager*)malloc(sizeof(UserManager));
        userManager->count = 0;
    }
    return userManager;
}

void add_user(const char* username, int age) {
    UserManager* um = get_user_manager();
    if (um->count < MAX_USERS) {
        strcpy(um->users[um->count].username, username);
        um->users[um->count].age = age;
        um->count++;
    }
}

void print_users() {
    UserManager* um = get_user_manager();
    for (int i = 0; i < um->count; i++) {
        printf("User %d: %s, Age: %d\n", i + 1, um->users[i].username, um->users[i].age);
    }
}

int main() {
    srand(time(0));

    add_user("Alice", 30);
    add_user("Bob", 25);
    add_user("Charlie", 35);

    print_users();

    return 0;
}