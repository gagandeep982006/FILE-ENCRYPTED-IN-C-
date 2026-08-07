#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <mysql.h>
#include <unordered_set>
#include "DB.hpp"
#include "DBCDOperations.hpp"
#include "DBUOperations.hpp"
#include "DBROperations.hpp"

using namespace std;

int getValidInt(const string &prompt = "Enter choice: ") {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a valid number: ";
    }
    return value;
}

unsigned long int getValidUnsignedLong(const string &prompt) {
    unsigned long int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a valid number: ";
    }
    return value;
}

unsigned long long int getValidUnsignedLongLong(const string &prompt) {
    unsigned long long int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a valid non-negative number: ";
    }
    return value;
}

void showMainMenu() {
    cout << "\n==========================================\n";
    cout << "     LIBRARY MANAGEMENT SYSTEM (CLI)     \n";
    cout << "==========================================\n";
    cout << "1. Add Operations (Member, Book, Author, Category, Issue)\n";
    cout << "2. Remove Operations (Member, Book, Author, Category, Return)\n";
    cout << "3. Update Operations (Member, Book, Author, Category, Phone)\n";
    cout << "4. Read & View Operations (Details, Copies, Search)\n";
    cout << "5. System Analysis & Statistics\n";
    cout << "0. Exit\n";
    cout << "------------------------------------------\n";
}

void showAddMenu() {
    cout << "\n--- ADD MENU ---\n";
    cout << "1. Add Member\n";
    cout << "2. Add Category\n";
    cout << "3. Add Author\n";
    cout << "4. Add Book (With Copies Integration)\n";
    cout << "5. Add Standalone Book Copy\n";
    cout << "6. Issue Book\n";
    cout << "0. Back\n";
}

void showRemoveMenu() {
    cout << "\n--- REMOVE MENU ---\n";
    cout << "1. Remove Member\n";
    cout << "2. Remove Category\n";
    cout << "3. Remove Author\n";
    cout << "4. Remove Book\n";
    cout << "5. Remove Book Copy\n";
    cout << "6. Remove Issued Book (Return Book)\n";
    cout << "0. Back\n";
}

void showUpdateMenu() {
    cout << "\n--- UPDATE MENU ---\n";
    cout << "1. Update Member\n";
    cout << "2. Update Phone Numbers\n";
    cout << "3. Update Author\n";
    cout << "4. Update Category\n";
    cout << "5. Update Book\n";
    cout << "0. Back\n";
}

void showReadMenu() {
    cout << "\n--- READ & VIEW MENU ---\n";
    cout << "1. View Member Details\n";
    cout << "2. View Member Borrowed Books\n";
    cout << "3. View Borrowed Books by Book Copy ID\n";
    cout << "4. View Issued Book Copies for a Book ID\n";
    cout << "5. View Not Issued Book Copies for a Book ID\n";
    cout << "6. View Book Details by Book ID\n";
    cout << "7. View Book Details by Book Copy ID\n";
    cout << "8. View Book Copies for a Book ID\n";
    cout << "9. View All Authors\n";
    cout << "10. View All Categories\n";
    cout << "0. Back\n";
}

void showAnalysisMenu() {
    cout << "\n--- SYSTEM ANALYSIS MENU ---\n";
    cout << "1. Total Members Count\n";
    cout << "2. Total Books Count\n";
    cout << "3. Total Book Copies Count\n";
    cout << "4. Total Issued Books Count\n";
    cout << "0. Back\n";
}

int main() {
    MYSQL *conn = mysql_init(nullptr);
    Db::loadENV(".env");

    if (conn == nullptr) {
        cout << "Initialization failed\n";
        return 1;
    }

    conn = mysql_real_connect(
        conn,
        "localhost",
        "root",
        Db::ENV["DB_PASSWORD"].c_str(),
        nullptr,
        3306,
        nullptr,
        0);

    if (!conn) {
        cout << "Connection Failed!\n";
        cout << mysql_error(conn) << endl;
        return 1;
    }

    cout << "Connected Successfully!\n";
    Db library(conn);

    if (!Db::dbflag) {
        cout << "Database initialization failed.\n";
        mysql_close(conn);
        return 1;
    }

    DBCDOperation cdOps(conn);
    DBROperation rOps(conn);
    DBUOperation uOps(conn);

    int mainChoice = -1;

    while (mainChoice != 0) {
        showMainMenu();
        mainChoice = getValidInt("Enter choice: ");

        switch (mainChoice) {
            case 1: {
                int addChoice = -1;
                while (addChoice != 0) {
                    showAddMenu();
                    addChoice = getValidInt("Enter choice: ");
                    switch (addChoice) {
                        case 1: {
                            string name, dob;
                            unsigned long int id = getValidUnsignedLong("Enter Member ID: ");
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter Member Name: ";
                            getline(cin, name);
                            cout << "Enter DOB (YYYY-MM-DD): ";
                            cin >> dob;
                            int phoneCount = getValidInt("How many phone numbers? ");
                            vector<unsigned long long int> phones(phoneCount);
                            for (int i = 0; i < phoneCount; ++i) {
                                phones[i] = getValidUnsignedLongLong("Enter Phone #" + to_string(i + 1) + ": ");
                            }
                            cdOps.addMember(name, dob, id, phones);
                            break;
                        }
                        case 2: {
                            string categoryName;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter Category Name: ";
                            getline(cin, categoryName);
                            unsigned long int categoryID = getValidUnsignedLong("Enter Category ID (Enter 0 for Auto-Increment): ");
                            if (categoryID == 0) categoryID = ULONG_MAX;
                            cdOps.addCategory(categoryName, categoryID);
                            break;
                        }
                        case 3: {
                            string authorName;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter Author Name: ";
                            getline(cin, authorName);
                            unsigned long int authorID = getValidUnsignedLong("Enter Author ID (Enter 0 for Auto-Increment): ");
                            if (authorID == 0) authorID = ULONG_MAX;
                            cdOps.addAuthor(authorName, authorID);
                            break;
                        }
                        case 4: {
                            string title;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter Book Title: ";
                            getline(cin, title);
                            unsigned long int quantity = getValidUnsignedLong("Enter Total Quantity (Available Copies): ");
                            unsigned long int authorID = getValidUnsignedLong("Enter Author ID: ");
                            unsigned long int categoryID = getValidUnsignedLong("Enter Category ID: ");
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID (Enter 0 for Auto-Increment): ");
                            if (bookID == 0) bookID = ULONG_MAX;

                            unordered_set<unsigned long int> uniqueCopyIDs;

                            cout << "\n--- Enter " << quantity << " Unique Book Copy IDs ---\n";
                            while (uniqueCopyIDs.size() < quantity) {
                                unsigned long int copyID = getValidUnsignedLong("Enter BookCopyID for Copy #" + to_string(uniqueCopyIDs.size() + 1) + ": ");

                                auto [it, inserted] = uniqueCopyIDs.insert(copyID);
                                if (!inserted) {
                                    cout << "Error: You already entered this BookCopyID in this batch. Try again.\n";
                                }
                            }

                            vector<unsigned long int> copyIDs(uniqueCopyIDs.begin(), uniqueCopyIDs.end());

                            cdOps.addBookWithCopies(title, quantity, authorID, categoryID, bookID,copyIDs);
                            break;
                        }
                        case 5: {
                            unsigned long int copyID = getValidUnsignedLong("Enter BookCopyID: ");
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID: ");
                            cdOps.addBookCopy(copyID, bookID);
                            break;
                        }
                        case 6: {
                            unsigned long int memberID = getValidUnsignedLong("Enter Member ID: ");
                            unsigned long int copyID = getValidUnsignedLong("Enter BookCopyID: ");
                            string issuedOn;
                            cout << "Enter Issued Date (YYYY-MM-DD): ";
                            cin >> issuedOn;
                            cdOps.addIssueBook(memberID, copyID, issuedOn);
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid Option.\n";
                    }
                }
                break;
            }

            case 2: {
                int remChoice = -1;
                while (remChoice != 0) {
                    showRemoveMenu();
                    remChoice = getValidInt("Enter choice: ");
                    switch (remChoice) {
                        case 1: {
                            unsigned long int id = getValidUnsignedLong("Enter Member ID to remove: ");
                            cdOps.removeMember(id);
                            break;
                        }
                        case 2: {
                            unsigned long int id = getValidUnsignedLong("Enter Category ID to remove: ");
                            cdOps.removeCategory(id);
                            break;
                        }
                        case 3: {
                            unsigned long int id = getValidUnsignedLong("Enter Author ID to remove: ");
                            cdOps.removeAuthor(id);
                            break;
                        }
                        case 4: {
                            unsigned long int id = getValidUnsignedLong("Enter Book ID to remove: ");
                            cdOps.removeBook(id);
                            break;
                        }
                        case 5: {
                            unsigned long int id = getValidUnsignedLong("Enter BookCopyID to remove: ");
                            cdOps.removeBookCopy(id);
                            break;
                        }
                        case 6: {
                            unsigned long int id = getValidUnsignedLong("Enter BookCopyID to return: ");
                            cdOps.removeIssueBook(id);
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid Option.\n";
                    }
                }
                break;
            }

            case 3: { 
                int updChoice = -1;
                while (updChoice != 0) {
                    showUpdateMenu();
                    updChoice = getValidInt("Enter choice: ");
                    switch (updChoice) {
                        case 1: {
                            unsigned long int id = getValidUnsignedLong("Enter Member ID: ");
                            string name, dob;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter New Name: ";
                            getline(cin, name);
                            cout << "Enter New DOB (YYYY-MM-DD): ";
                            cin >> dob;
                            uOps.updateMember(id, name, dob);
                            break;
                        }
                        case 2: {
                            unsigned long int id = getValidUnsignedLong("Enter Member ID: ");
                            int phoneCount = getValidInt("How many phone numbers? ");
                            vector<unsigned long long int> phones(phoneCount);
                            for (int i = 0; i < phoneCount; ++i) {
                                phones[i] = getValidUnsignedLongLong("Enter Phone #" + to_string(i + 1) + ": ");
                            }
                            uOps.updatePhoneNo(id, phones);
                            break;
                        }
                        case 3: {
                            unsigned long int id = getValidUnsignedLong("Enter Author ID: ");
                            string name;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter New Author Name: ";
                            getline(cin, name);
                            uOps.updateAuthor(name, id);
                            break;
                        }
                        case 4: {
                            unsigned long int id = getValidUnsignedLong("Enter Category ID: ");
                            string name;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter New Category Name: ";
                            getline(cin, name);
                            uOps.updateCategory(name, id);
                            break;
                        }
                        case 5: {
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID: ");
                            string title;
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Enter New Title: ";
                            getline(cin, title);
                            unsigned long int authorID = getValidUnsignedLong("Enter New Author ID (Enter 0 to keep existing): ");
                            if (authorID == 0) authorID = ULONG_MAX;
                            unsigned long int categoryID = getValidUnsignedLong("Enter New Category ID (Enter 0 to keep existing): ");
                            if (categoryID == 0) categoryID = ULONG_MAX;
                            uOps.updateBook(bookID, title, authorID, categoryID);
                            break;
                        }
                        case 0:
                            break;
                        default:
                            cout << "Invalid Option.\n";
                    }
                }
                break;
            }

            case 4: {
                int readChoice = -1;
                while (readChoice != 0) {
                    showReadMenu();
                    readChoice = getValidInt("Enter choice: ");
                    switch (readChoice) {
                        case 1: {
                            unsigned long int id = getValidUnsignedLong("Enter Member ID: ");
                            rOps.getMember(id);
                            break;
                        }
                        case 2: {
                            unsigned long int id = getValidUnsignedLong("Enter Member ID: ");
                            rOps.getBorrowBooks(id);
                            break;
                        }
                        case 3: {
                            unsigned long int copyID = getValidUnsignedLong("Enter BookCopyID: ");
                            rOps.getBorrwoBooksByBookID(copyID);
                            break;
                        }
                        case 4: {
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID: ");
                            rOps.getIssuedBookCopies(bookID);
                            break;
                        }
                        case 5: {
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID: ");
                            rOps.getNotIssuedBookCopies(bookID);
                            break;
                        }
                        case 6: {
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID: ");
                            rOps.getBookDetails(bookID);
                            break;
                        }
                        case 7: {
                            unsigned long int copyID = getValidUnsignedLong("Enter BookCopyID: ");
                            rOps.getBookDetailsByBookCopyID(copyID);
                            break;
                        }
                        case 8: {
                            unsigned long int bookID = getValidUnsignedLong("Enter Book ID: ");
                            rOps.getBookCopies(bookID);
                            break;
                        }
                        case 9:
                            rOps.getAuthors();
                            break;
                        case 10:
                            rOps.getCategory();
                            break;
                        case 0:
                            break;
                        default:
                            cout << "Invalid Option.\n";
                    }
                }
                break;
            }

            case 5: { 
                int anaChoice = -1;
                while (anaChoice != 0) {
                    showAnalysisMenu();
                    anaChoice = getValidInt("Enter choice: ");
                    switch (anaChoice) {
                        case 1:
                            rOps.getTotalMember();
                            break;
                        case 2:
                            rOps.getTotalBooks();
                            break;
                        case 3:
                            rOps.getTotalBookCopies();
                            break;
                        case 4:
                            rOps.getTotalIssuedBooks();
                            break;
                        case 0:
                            break;
                        default:
                            cout << "Invalid Option.\n";
                    }
                }
                break;
            }

            case 0:
                cout << "Exiting system. Goodbye!\n";
                break;

            default:
                cout << "Invalid main choice. Try again.\n";
        }
    }

    mysql_close(conn);
    return 0;
}
