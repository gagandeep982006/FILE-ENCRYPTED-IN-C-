#include <mysql.h>
#include<map>
#include<string>
using namespace std;

class Db{
    const char* createDb = "CREATE DATABASE IF NOT EXISTS library;";
    const char* createAuthor = "CREATE TABLE IF NOT EXISTS authors("
                                    "authorID INT PRIMARY KEY AUTO_INCREMENT,"
                                    "authorName VARCHAR(255) NOT NULL"
                                ");";
    const char* createCategories = "CREATE TABLE IF NOT EXISTS categories("
                                        "categoryID INT PRIMARY KEY AUTO_INCREMENT,"
                                        "categoryName VARCHAR(255) NOT NULL"
                                    ");";
    const char* createBooks = "CREATE TABLE IF NOT EXISTS Books("
                                    "bookID INT PRIMARY KEY AUTO_INCREMENT,"
                                    "Title VARCHAR(100),"
                                    "Quantity INT NOT NULL,"
                                    "Avaliblequantity INT NOT NULL,"
                                    "authorID INT,"
                                    "categoryID INT,"
                                    "Foreign Key (authorID) REFERENCES authors(authorID) ON DELETE CASCADE,"
                                    "Foreign Key (categoryID) REFERENCES categories(categoryID) ON DELETE CASCADE"
                                ");";
    const char* createBooksCopies = "CREATE TABLE IF NOT EXISTS BookCopies("
                                        "BookCopyID INT PRIMARY KEY,"
                                        "bookID INT,"
                                        "Foreign Key (bookID) REFERENCES Books(bookID) ON DELETE CASCADE"
                                    ");";
    const char* createMembers = "CREATE TABLE IF NOT EXISTS Members("
                                    "MemberID INT PRIMARY KEY AUTO_INCREMENT,"
                                    "name VARCHAR(50) NOT NULL,"
                                    "DOB DATE NOT NULL"
                                ");";
    const char* createPhoneNo = "CREATE TABLE IF NOT EXISTS PhoneNo("
                                    "PhoneNoID INT AUTO_INCREMENT PRIMARY KEY,"
                                    "MemberID INT NOT NULL,"
                                    "Number BIGINT NOT NULL,"
                                    "FOREIGN KEY(MemberID) REFERENCES Members(MemberID) ON DELETE CASCADE"
                                ");";
    const char* createIssueRecords = "CREATE TABLE IF NOT EXISTS IssueRecords("
                                        "MemberID INT NOT NULL,"
                                        "BookCopyID INT NOT NULL,"
                                        "issuedOn DATE NOt NULL,"
                                        "PRIMARY KEY(BookCopyID),"
                                        "Foreign Key (MemberID) REFERENCES Members(MemberID) ON DELETE CASCADE,"
                                        "Foreign Key (BookCopyID) REFERENCES BookCopies(BookCopyID) ON DELETE CASCADE"
                                    ");";
    public:
        static bool dbflag ;
        static map<string,string> ENV;
        Db(MYSQL*);
        static void loadENV(const string &filename);
};
