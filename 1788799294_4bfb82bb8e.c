#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_USERS 100

typedef struct User {
    int id;
    char name[50];
} User;

typedef struct UserManager {
    User users[MAX_USERS];
    int count;
    struct UserManager* instance;
} UserManager;

UserManager* UserManagerGetInstance() {
    static UserManager instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.count = 0;
    }
    return instance.instance;
}

void UserManagerAddUser(UserManager* manager, User user) {
    if (manager->count < MAX_USERS) {
        manager->users[manager->count] = user;
        manager->count++;
    }
}

void UserManagerDisplayUsers(UserManager* manager) {
    for (int i = 0; i < manager->count; i++) {
        printf("User ID: %d, User Name: %s\n", manager->users[i].id, manager->users[i].name);
    }
}

int main() {
    srand(time(NULL));
    UserManager* userManager = UserManagerGetInstance();

    for (int i = 0; i < 5; i++) {
        User user;
        user.id = rand() % 1000;
        snprintf(user.name, 50, "User%d", i);
        UserManagerAddUser(userManager, user);
    }

    UserManagerDisplayUsers(userManager);

    return 0;
}