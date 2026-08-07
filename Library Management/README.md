# 📚 Library Management System

```{=html}
<p align="center">
```
A feature-rich **Command Line Library Management System** built in
**Modern C++** using the **MySQL C API (using the mysql.h interface) (`mysql.h`)**. It demonstrates
relational database design, SQL, transactions, and object-oriented
programming without using any ORM or external frameworks.
```{=html}
</p>
```

------------------------------------------------------------------------

## ✨ About the Project

This project was developed to understand how a real-world Library
Management System works at the database level.

Instead of treating a book as a single entity, the system models
**physical book copies**, making it possible to issue and return
individual copies while maintaining inventory consistency.

The application automatically creates the required database and tables
(if they do not already exist), connects to MariaDB, and provides a
menu-driven command-line interface for managing the entire library.

------------------------------------------------------------------------

# 🚀 Features

## 👤 Member Management

-   Add new members
-   Update member information
-   Delete members
-   Store multiple phone numbers
-   View member details
-   View all books borrowed by a member

------------------------------------------------------------------------

## 📖 Book Management

-   Add books
-   Add physical book copies
-   Update book details
-   Remove books
-   Remove individual book copies
-   View complete book information
-   View all copies of a book

------------------------------------------------------------------------

## ✍️ Author Management

-   Add Author
-   Update Author
-   Delete Author
-   Display all Authors

------------------------------------------------------------------------

## 🏷️ Category Management

-   Add Category
-   Update Category
-   Delete Category
-   Display all Categories

------------------------------------------------------------------------

## 🔄 Issue / Return System

-   Issue a particular physical copy
-   Return books
-   Prevent issuing unavailable books
-   Prevent deleting issued books
-   Automatically update available quantity

------------------------------------------------------------------------

## 📊 Database Analysis

-   Total Members
-   Total Books
-   Total Book Copies
-   Total Issued Books

------------------------------------------------------------------------

# 🗄 Database Design

The project follows **database normalization** by separating data into
multiple related tables.

``` text
Authors
    │
    ├───────────────┐
                    │
Categories          │
    │               │
    └──────┐        │
           ▼        ▼
         Books
           │
           ▼
      BookCopies
           │
           ▼
      IssueRecords
           ▲
           │
        Members
           │
           ▼
        PhoneNo
```

## Why BookCopies?

Many beginner projects only store

``` text
Book
Quantity = 10
```

This project stores

``` text
Book
 │
 ├── Copy 1001
 ├── Copy 1002
 ├── Copy 1003
```

This allows:

-   tracking every physical copy
-   issuing a specific copy
-   knowing exactly which copy is borrowed
-   maintaining correct availability

------------------------------------------------------------------------

# 🛠 Technologies

  Category    Technology
  ----------- --------------------------------------
  Language    C++
  Database    MySQL
  Connector   MariaDB C Connector (`mysql.h`)
  Compiler    MinGW64 (MSYS2)
  Concepts    OOP, SQL, Transactions, Foreign Keys

------------------------------------------------------------------------

# 📂 Project Structure

``` text
LibraryManagementSystem/
│
├── main.cpp
│
├── DB.cpp
├── DB.hpp
│
├── DBCDOperations.cpp
├── DBCDOperations.hpp
│
├── DBROperations.cpp
├── DBROperations.hpp
│
├── DBUOperations.cpp
├── DBUOperations.hpp
│
├── .env
└── README.md
```

------------------------------------------------------------------------

# 🧩 Architecture

``` text
               User
                 │
                 ▼
          Command Line Menu
                 │
 ┌───────────────┼────────────────┐
 ▼               ▼                ▼
Create/Delete    Update           Read
(DBCD)           (DBU)            (DBR)
                 │
                 ▼
             MariaDB
```

------------------------------------------------------------------------

# 💡 SQL Concepts Used

-   CRUD Operations
-   INNER JOIN
-   USING()
-   COUNT()
-   Aggregate Functions
-   Subqueries
-   Transactions
-   Foreign Keys
-   Referential Integrity

------------------------------------------------------------------------

# 🔒 Data Integrity

The project uses transactions for operations where multiple SQL
statements must either all succeed or all fail.

Examples:

-   Member Creation
-   Issue Book
-   Return Book
-   Remove Book Copy

If any query fails:

-   ROLLBACK

Otherwise:

-   COMMIT

This keeps the database consistent.

------------------------------------------------------------------------

# ▶️ How to Run

## Requirements

-   MySQL Server
-   MariaDB Connector/C
-   MSYS2 MinGW64
-   g++

Compile

``` bash
g++ *.cpp -lmariadb -o library
```

Run

``` bash
./library
```
``` bash
create a .env file and add DB_PASSWORD=YOUR_PASSWORD (in the place of YOUR_PASSWORD enter your sql password)
```
------------------------------------------------------------------------

# 🖥 Example Workflow

``` text
Start Program

↓

Connect MySQL

↓

Create Database Automatically

↓

Display Main Menu

↓

Select Operation

↓

Execute SQL Query

↓

Display Result

↓

Repeat
```

------------------------------------------------------------------------

# 📈 Future Improvements

-   Prepared Statements
-   Authentication
-   Fine Management
-   Search Filters
-   Export Reports
-   GUI (Qt)
-   Logging

------------------------------------------------------------------------

# 🎓 What I Learned

Through this project I learned:

-   Relational Database Design
-   Database Normalization
-   SQL Query Writing
-   Transactions
-   JOIN Operations
-   Foreign Keys
-   MySQL C API (using the mysql.h interface)
-   Object-Oriented Programming
-   Menu Driven Application Design

------------------------------------------------------------------------

# 📄 License

This project is released for educational purposes.
