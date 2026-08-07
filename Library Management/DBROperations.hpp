#include<iostream>
#include<string>
#include<cstdint>
#include<mysql.h>
using namespace std;

class DBROperation{
    MYSQL* conn;
    public:
        DBROperation(MYSQL* pconn);
        bool getMember(const unsigned long int &MemberID);

        bool getBorrowBooks(const unsigned long int &MemberID);
        bool getBorrwoBooksByBookID(const unsigned long int &BookCopyID);
        bool getIssuedBookCopies(const unsigned long int &bookID);
        bool getNotIssuedBookCopies(const unsigned long int &bookID);
        bool getBookDetails(const unsigned long int &bookID);

        bool getBookDetailsByBookCopyID(const unsigned long int &BookCopyID);

        bool getBookCopies(const unsigned long int & BookID);
        bool getCategory();
        bool getAuthors();

        bool getTotalMember();

        bool getTotalBooks();
        bool getTotalBookCopies();
        bool getTotalIssuedBooks();
};