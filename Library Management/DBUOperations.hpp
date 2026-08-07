#include<iostream>
#include<string>
#include<cstdint>
#include<mysql.h>
#include<vector>
using namespace std;

class DBUOperation{
    MYSQL *conn;
    public:
        DBUOperation(MYSQL* pconn);

        bool updateAuthor(const string& authorName,const unsigned long int &authorID);
        bool updateCategory(const string &categoryName,const unsigned long int &categoryID);

        bool updatePhoneNo(const unsigned long int &MemberID,vector<unsigned long long int> &PhoneNumber);

        bool updateBook(const unsigned long int bookID,const string &Title,const unsigned long int &authorID = ULONG_MAX,const unsigned long int &categoryID = ULONG_MAX);

        bool updateMember(const unsigned long int MemberID,const string &name,const string &DOB);
};
