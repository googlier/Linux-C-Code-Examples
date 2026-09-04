#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    char title[100];
    char author[100];
} Book;

typedef struct {
    Book *books[MAX_BOOKS];
    int count;
} Library;

void add_book(Library *lib, char *title, char *author) {
    if (lib->count < MAX_BOOKS) {
        lib->books[lib->count] = (Book *)malloc(sizeof(Book));
        strcpy(lib->books[lib->count]->title, title);
        strcpy(lib->books[lib->count]->author, author);
        lib->count++;
    }
}

void display_books(Library *lib) {
    for (int i = 0; i < lib->count; i++) {
        printf("Title: %s, Author: %s\n", lib->books[i]->title, lib->books[i]->author);
    }
}

void free_library(Library *lib) {
    for (int i = 0; i < lib->count; i++) {
        free(lib->books[i]);
    }
    lib->count = 0;
}

int main() {
    Library library;
    add_book(&library, "1984", "George Orwell");
    add_book(&library, "To Kill a Mockingbird", "Harper Lee");
    display_books(&library);
    free_library(&library);
    return 0;
}