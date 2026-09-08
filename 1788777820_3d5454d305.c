#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
#define MAX_USERS 100

typedef struct {
    int id;
    char name[50];
} User;

typedef struct {
    User *users[MAX_USERS];
    int count;
} UserManager;

UserManager *get_user_manager() {
    static UserManager manager = {0};
    return &manager;
}

void add_user(User *user) {
    UserManager *manager = get_user_manager();
    if (manager->count < MAX_USERS) {
        manager->users[manager->count++] = user;
    } else {
        printf("User limit reached\n");
    }
}

void print_users() {
    UserManager *manager = get_user_manager();
    for (int i = 0; i < manager->count; i++) {
        printf("ID: %d, Name: %s\n", manager->users[i]->id, manager->users[i]->name);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 150; i++) {
        User *user = (User *)malloc(sizeof(User));
        user->id = i + 1;
        snprintf(user->name, 50, "User%d", i + 1);
        add_user(user);
    }
    print_users();
    return 0;
}