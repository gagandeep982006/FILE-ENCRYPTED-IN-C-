#include"DBROperations.hpp"

DBROperation::DBROperation(MYSQL* pconn):conn(pconn){}

bool DBROperation::getMember(const unsigned long int &MemberID){
    string query =
        "SELECT * "
        "FROM Members AS m "
        "JOIN PhoneNo AS p "
        "USING(MemberID) "
        "WHERE MemberID = " + to_string(MemberID) + ";";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"Member not found"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row = mysql_fetch_row(result);

    cout << "ID = " << (row[0] ? row[0] : "NULL") << endl;
    cout << "Name = " << (row[1] ? row[1] : "NULL") <<endl;
    cout << "DOB = " << (row[2] ? row[2] : "NULL") <<endl;
    cout<<"Phone Numbers: "<<endl;
    cout << "          " << (row[4] ? row[4] : "NULL") <<endl;
    while ((row = mysql_fetch_row(result))) {
        cout << "          " << (row[4] ? row[4] : "NULL") <<endl;
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getBorrowBooks(const unsigned long int &MemberID){
    string query = "select `BookCopyID`,`issuedOn` from issuerecords WHERE `MemberID` = " + to_string(MemberID) + ";";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No book is issued to this Member"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while ((row = mysql_fetch_row(result))) {
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = " << (row[i] ? row[i] : "NULL") << ", ";
        }
        cout<<endl;
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getBorrwoBooksByBookID(const unsigned long int &BookCopyID){
    string query = "select `MemberID`,`issuedOn` from issuerecords WHERE `BookCopyID` = " + to_string(BookCopyID) + ";";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No book is issued with this BookCopyID"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while ((row = mysql_fetch_row(result))) {
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = " << (row[i] ? row[i] : "NULL") << ", ";
        }
        cout<<endl;
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getIssuedBookCopies(const unsigned long int &bookID){
    const string query = "SELECT issue.`BookCopyID` FROM issuerecords AS issue JOIN BookCopies AS bco USING(`BookCopyID`) WHERE bookID = " + to_string(bookID) + ";";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No bookCopies is issued"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while ((row = mysql_fetch_row(result))) {
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = " << (row[i] ? row[i] : "NULL") << ", ";
        }
        cout<<endl;
    }
    mysql_free_result(result);
    return true;
}

bool DBROperation::getNotIssuedBookCopies(const unsigned long int &bookID){
    const string query = "SELECT BookCopyID "
                        "FROM BookCopies "
                        "WHERE bookID = " + to_string(bookID) +
                        " AND BookCopyID NOT IN ("
                        "SELECT BookCopyID FROM issuerecords"
                        ");";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"All book are issued with the bookID"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while ((row = mysql_fetch_row(result))) {
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = " << (row[i] ? row[i] : "NULL") << ", ";
        }
        cout<<endl;
    }
    mysql_free_result(result);
    return true;
}

bool DBROperation::getBookDetails(const unsigned long int &bookID){
    const string query = "SELECT * FROM books AS b JOIN authors AS au USING(`authorID`) JOIN categories AS ca USING(`categoryID`) WHERE `bookID` = " + to_string(bookID) + ";";

        if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No book found"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    for (unsigned int i = 0; i < numFields; i++) {
        cout << fields[i].name << " = "
            << (row[i] ? row[i] : "NULL") << endl;
    }

    mysql_free_result(result);
    return true;

}

bool DBROperation::getBookDetailsByBookCopyID(const unsigned long int &BookCopyID){
    const string query = "SELECT * FROM books AS b JOIN authors AS au USING(`authorID`) JOIN categories AS ca USING(`categoryID`) WHERE `bookID` = (SELECT bookID FROM BookCopies WHERE BookCopyID = " + to_string(BookCopyID) + ");";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No bookcopy found with this bookcopyid"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row = mysql_fetch_row(result);
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    for (unsigned int i = 0; i < numFields; i++) {
        cout << fields[i].name << " = "
            << (row[i] ? row[i] : "NULL") << endl;
    }

    mysql_free_result(result);
    return true;

}

bool DBROperation::getBookCopies(const unsigned long int & BookID){
    const string query = "SELECT BookCopyID FROM bookcopies WHERE `bookID` = " + to_string(BookID) + ";";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"this is no copies of this book"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while((row = mysql_fetch_row(result))){
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = "
                << (row[i] ? row[i] : "NULL") << endl;
        }
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getAuthors(){
    const string query = "select * from authors;";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No authors in db"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while ((row = mysql_fetch_row(result))) {
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = " << (row[i] ? row[i] : "NULL") << ", ";
        }
        cout<<endl;
    }
    mysql_free_result(result);
    return true;
}

bool DBROperation::getCategory(){
    const string query = "select * from categories;";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);
    if(mysql_num_rows(result) == 0){
        cout<<"No category in db"<<endl;
        mysql_free_result(result);
        return false;
    }

    MYSQL_ROW row;
    MYSQL_FIELD* fields = mysql_fetch_fields(result);
    unsigned int numFields = mysql_num_fields(result);

    while ((row = mysql_fetch_row(result))) {
        for (unsigned int i = 0; i < numFields; i++) {
            cout << fields[i].name << " = " << (row[i] ? row[i] : "NULL") << ", ";
        }
        cout<<endl;
    }
    mysql_free_result(result);
    return true;
}

bool DBROperation::getTotalMember(){
    const string query = "select count(*) as Total from Members;";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row) {
        cout << "Total Members = " << row[0] << endl;
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getTotalBooks(){
    const string query = "select count(*) as Total from Books;";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row) {
        cout << "Total Books = " << row[0] << endl;
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getTotalBookCopies(){
    const string query = "select count(*) as Total from BookCopies;";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row) {
        cout << "Total BookCopies = " << row[0] << endl;
    }

    mysql_free_result(result);
    return true;
}

bool DBROperation::getTotalIssuedBooks(){
    const string query = "select count(*) as Total from IssueRecords;";

    if (mysql_query(conn, query.c_str())) {
        cout << mysql_error(conn) << endl;
        return false;
    }

    MYSQL_RES* result = mysql_store_result(conn);

    MYSQL_ROW row = mysql_fetch_row(result);

    if (row) {
        cout << "Total Issue Books = " << row[0] << endl;
    }

    mysql_free_result(result);
    return true;
}