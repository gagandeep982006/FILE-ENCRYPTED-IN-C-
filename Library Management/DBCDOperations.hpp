#include<string>
#include<mysql.h>
#include<cstdint>
#include<vector>
#include<iostream>
using namespace std;

class DBCDOperation{
    MYSQL *conn;
    public:
        DBCDOperation(MYSQL *pconn);
        bool addMember(const string &name,const string &dob,const unsigned long int & memberId,const vector<unsigned long long int> &phoneNumber);

        bool removeMember(const unsigned long int &memberId);

        bool addCategory(const string &categoryname,const unsigned long int &categoryID = ULONG_MAX);

        bool removeCategory(const unsigned long int &categoryID);

        bool addAuthor(const string &authorname,const unsigned long int &authorID = ULONG_MAX);

        bool removeAuthor(const unsigned long int &authorID);

        bool addBook(const string &Title,const unsigned long int &Quantity,const unsigned long int &authorID,const unsigned long int &categoryID,const unsigned long int &bookID = ULONG_MAX);

        bool removeBook(const unsigned long int &bookID);

        bool addBookCopy(const unsigned long int & BookCopyID,const unsigned long int &bookID);
        bool addBookWithCopies(const string &Title,const unsigned long int &Quantity,const unsigned long int &authorID,const unsigned long int &categoryID, const unsigned long int &bookID,const vector<unsigned long int> &copyIDs);

        bool removeBookCopy(const unsigned long int &BookCopyID);

        bool addIssueBook(const unsigned long int &MemberID,const unsigned long int &BookCopyID,const string &issuedOn);
        
        bool removeIssueBook(const unsigned long int &BookCopyID);
};
