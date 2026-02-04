#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOKS 1000
#define MAX_USERS 50

struct User {
    char name[100];
};

struct Book {
    char title[100];
    char author[100];
    int available;
    struct User *borrower;
    time_t dueDate;
};

struct Library {
    struct Book books[MAX_BOOKS];
    struct User users[MAX_USERS];
    int bookCount;
    int userCount;
};

struct Library myLibrary; // Global library variable

int loginLibrarian() {
    char password[100];
    printf("Enter librarian password: ");
    scanf(" %[^\n]", password);
    // Add your logic for checking the librarian password
    // For simplicity, let's assume the password is "admin"
    return (strcmp(password, "admin") == 0);
}
void addBook(struct Library *library, const char *title, const char *author, int quantity) {
    int i;
	for (i = 0; i < quantity && library->bookCount < MAX_BOOKS; i++) {
        struct Book newBook;
        strcpy(newBook.title, title);
        strcpy(newBook.author, author);
        newBook.available = 1;
        newBook.borrower = NULL;
        newBook.dueDate = 0;
        library->books[library->bookCount++] = newBook;
    }
}
void initializeLibrary() {
    addBook(&myLibrary, "The Catcher in the Rye", "J.D. Salinger", 15);
    addBook(&myLibrary, "To Kill a Mockingbird", "Harper Lee", 30);
    addBook(&myLibrary, "1984", "George Orwell", 17);
    addBook(&myLibrary, "The Great Gatsby", "F. Scott Fitzgerald", 22);
    addBook(&myLibrary, "Brave New World", "Aldous Huxley", 64);
    addBook(&myLibrary, "One Hundred Years of Solitude", "Gabriel Garcia Marquez", 16);
    addBook(&myLibrary, "The Lord of the Rings", "J.R.R. Tolkien", 3);
    addBook(&myLibrary, "Harry Potter and the Sorcerer's Stone", "J.K. Rowling", 25);
    addBook(&myLibrary, "The Hobbit", "J.R.R. Tolkien", 21);
    addBook(&myLibrary, "Pride and Prejudice", "Jane Austen", 4);
    addBook(&myLibrary, "The Da Vinci Code", "Dan Brown", 13);
    addBook(&myLibrary, "The Alchemist", "Paulo Coelho", 6);
    addBook(&myLibrary, "The Shining", "Stephen King", 2);
    addBook(&myLibrary, "The Hunger Games", "Suzanne Collins", 35);
    addBook(&myLibrary, "The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 30);
    addBook(&myLibrary, "The Road", "Cormac McCarthy", 40);
    addBook(&myLibrary, "The Girl with the Dragon Tattoo", "Stieg Larsson", 113);
    addBook(&myLibrary, "A Song of Ice and Fire", "George R.R. Martin", 50);
    addBook(&myLibrary, "The Color Purple", "Alice Walker", 2);
    addBook(&myLibrary, "The Kite Runner", "Khaled Hosseini", 4);
}

int countAvailableCopies(const struct Library *library, const char *title) {
    int count = 0;
	int i;
    for (i = 0; i < library->bookCount; i++) {
        if (strcmp(library->books[i].title, title) == 0 && library->books[i].available) {
            count++;
        }
    }

    return count;
}

void displayBooks(const struct Library *library) {
    printf("\nList of Books:\n");

    // Create an array to keep track of displayed book titles
    char displayedTitles[MAX_BOOKS][100];
    int uniqueTitles = 0;
	int i,j;
    for (i = 0; i < library->bookCount; i++) {
        // Check if the title has been displayed before
        int titleAlreadyDisplayed = 0;
        for (j = 0; j < uniqueTitles; j++) {
            if (strcmp(displayedTitles[j], library->books[i].title) == 0) {
                titleAlreadyDisplayed = 1;
                break;
            }
        }

        // If the title is not displayed, print book details and mark it as displayed
        if (!titleAlreadyDisplayed) {
            printf("Title: %s\n", library->books[i].title);
            printf("Author: %s\n", library->books[i].author);
            printf("Available Copies: %d\n", countAvailableCopies(library, library->books[i].title));
            printf("\n");

            // Add the title to the displayedTitles array
            strcpy(displayedTitles[uniqueTitles], library->books[i].title);
            uniqueTitles++;
        }
    }

    if (uniqueTitles == 0) {
        printf("No books available in the library.\n");
    }
}


void borrowBook(struct Library *library, int bookIndex, const char *userName) {
    if (bookIndex >= 1 && bookIndex <= library->bookCount) {
        if (library->books[bookIndex - 1].available) {
            library->books[bookIndex - 1].available = 0;
            library->books[bookIndex - 1].borrower = &library->users[library->userCount++];
            strcpy(library->books[bookIndex - 1].borrower->name, userName);

            // Set due date to 7 days from now
            library->books[bookIndex - 1].dueDate = time(NULL) + 7 * 24 * 60 * 60;

            printf("Book \"%s\" has been borrowed by %s.\n", library->books[bookIndex - 1].title,
                   library->books[bookIndex - 1].borrower->name);
            printf("Due Date: %s", ctime(&library->books[bookIndex - 1].dueDate));
        } else {
            printf("Sorry, the book \"%s\" is not available.\n", library->books[bookIndex - 1].title);
        }
    } else {
        printf("Invalid book index.\n");
    }
}

void returnBook(struct Library *library, int bookIndex) {
    if (bookIndex >= 1 && bookIndex <= library->bookCount) {
        if (!library->books[bookIndex - 1].available) {
            printf("Book \"%s\" has been returned by %s.\n", library->books[bookIndex - 1].title,
                   library->books[bookIndex - 1].borrower->name);
            library->books[bookIndex - 1].available = 1;
            library->books[bookIndex - 1].borrower = NULL;
            library->books[bookIndex - 1].dueDate = 0;
        } else {
            printf("This book is already in the library.\n");
        }
    } else {
        printf("Invalid book index.\n");
    }
}

void addUser(struct Library *library, const char *userName) {
    if (library->userCount < MAX_USERS) {
        strcpy(library->users[library->userCount++].name, userName);
        printf("User \"%s\" added successfully!\n", userName);
    } else {
        printf("Maximum user limit reached, cannot add more users.\n");
    }
}

void displayUsers(const struct Library *library) {
    printf("User List:\n");
    int i;
    for (i = 0; i < library->userCount; i++) {
        printf("%d. %s\n", i + 1, library->users[i].name);
    }
}

void removeUser(struct Library *library, int userIndex) {
    if (userIndex >= 1 && userIndex <= library->userCount) {
        printf("User \"%s\" has been removed.\n", library->users[userIndex - 1].name);
        // Remove the user by shifting the remaining users in the array
        int i;
        for (i = userIndex - 1; i < library->userCount - 1; i++) {
            library->users[i] = library->users[i + 1];
        }
        library->userCount--;
    } else {
        printf("Invalid user index.\n");
    }
}

int main() {
    myLibrary.bookCount = 0;
    myLibrary.userCount = 0;

    initializeLibrary(); // Initialize the library with pre-stored book details

    int roleChoice;
    do {
        printf("Select your role:\n");
        printf("1. Librarian\n");
        printf("2. User\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &roleChoice);

        switch (roleChoice) {
            case 1: {
                if (!loginLibrarian()) {
                    printf("Librarian login failed.\n");
                    break;
                }

                int choice;
                do {
                    printf("\nLibrarian Menu\n");
                    printf("1. Add a Book\n");
                    printf("2. Display Books\n");
                    printf("3. Borrow a Book\n");
                    printf("4. Return a Book\n");
                    printf("5. Add a User\n");
                    printf("6. Display Users\n");
                    printf("7. Remove a User\n");
                    printf("0. Logout\n");
                    printf("Enter your choice: ");
                    scanf("%d", &choice);

                    switch (choice) {
                        case 1: {
                            char title[100], author[100];
                            int quantity;
                            printf("Enter the title of the book: ");
                            scanf(" %[^\n]", title);
                            printf("Enter the author of the book: ");
                            scanf(" %[^\n]", author);
                            printf("Enter the quantity of books to add: ");
                            scanf("%d", &quantity);
                            addBook(&myLibrary, title, author, quantity);
                            break;
                        }
                        case 2:
                            displayBooks(&myLibrary);
                            break;
                        case 3: {
                            int bookIndex;
                            char userName[100];
                            printf("Enter your name: ");
                            scanf(" %[^\n]", userName);
                            printf("Enter the index of the book you want to borrow: ");
                            scanf("%d", &bookIndex);
                            borrowBook(&myLibrary, bookIndex, userName);
                            break;
                        }
                        case 4: {
                            int bookIndex;
                            printf("Enter the index of the book you want to return: ");
                            scanf("%d", &bookIndex);
                            returnBook(&myLibrary, bookIndex);
                            break;
                        }
                        case 5: {
                            char userName[100];
                            printf("Enter the name of the user: ");
                            scanf(" %[^\n]", userName);
                            addUser(&myLibrary, userName);
                            break;
                        }
                        case 6:
                            displayUsers(&myLibrary);
                            break;
                        case 7: {
                            int userIndex;
                            printf("Enter the index of the user you want to remove: ");
                            scanf("%d", &userIndex);
                            removeUser(&myLibrary, userIndex);
                            break;
                        }
                        case 0:
                            printf("Logging out...\n");
                            break;
                        default:
                            printf("Invalid choice. Please try again.\n");
                    }

                } while (choice != 0);

                break;
            }
            case 2: {
                int userChoice;
                do {
                    printf("\nUser Menu\n");
                    printf("1. Display Books\n");
                    printf("2. Borrow a Book\n");
                    printf("3. Return a Book\n");
                    printf("0. Logout\n");
                    printf("Enter your choice: ");
                    scanf("%d", &userChoice);

                    switch (userChoice) {
                        case 1:
                            displayBooks(&myLibrary);
                            break;
                        case 2: {
                            int bookIndex;
                            printf("Enter the index of the book you want to borrow: ");
                            scanf("%d", &bookIndex);
                            // For simplicity, let's assume the user's name is "User"
                            borrowBook(&myLibrary, bookIndex, "User");
                            break;
                        }
                        case 3: {
                            int bookIndex;
                            printf("Enter the index of the book you want to return: ");
                            scanf("%d", &bookIndex);
                            returnBook(&myLibrary, bookIndex);
                            break;
                        }
                        case 0:
                            printf("Logging out...\n");
                            break;
                        default:
                            printf("Invalid choice. Please try again.\n");
                    }

                } while (userChoice != 0);

                break;
            }
            case 0:
                printf("Exiting the Library Management System.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }

    } while (roleChoice != 0);

    return 0;
}
