# Library Management System 📚

This is a simple **Library Management System** written in **C** that allows librarians and users to manage books efficiently. The system provides functionalities such as adding books, borrowing and returning books, managing users, and displaying book availability.

## 🚀 Features

### 📖 For Librarians:
- Add new books with title, author, and quantity.
- View a list of available books with author details.
- Borrow and return books for users.
- Add and remove users from the system.
- Authenticate with a password (**default: "admin"**).

### 👤 For Users:
- Browse available books.
- Borrow a book (if available).
- Return borrowed books.

## 🛠️ How to Run

1. **Clone the repository**  
   ```sh
   git clone https://github.com/your-username/Library-Management-System.git
   ```
2. **Navigate to the project directory**  
   ```sh
   cd Library-Management-System
   ```
3. **Compile the C program**  
   ```sh
   gcc library_management.c -o library_management
   ```
4. **Run the program**  
   ```sh
   ./library_management
   ```

## 📌 Usage Guide

- **Librarian Mode**: Requires password authentication.
- **User Mode**: Can view and borrow/return books.
- Books are **automatically due in 7 days**.
- Multiple books of the same title are supported.

## 🏗️ Future Improvements
- Implement file storage for persistent data.
- Add a user-friendly UI.
- Support multiple users borrowing different books at the same time.
- Add book search functionality.

