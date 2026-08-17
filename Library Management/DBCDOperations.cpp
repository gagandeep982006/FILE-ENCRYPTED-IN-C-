#include "DBCDOperations.hpp"

DBCDOperation::DBCDOperation(MYSQL *pconn):conn(pconn){}

bool DBCDOperation::addMember(const string &name,const string &dob,const unsigned long int & memberId,const vector<unsigned long long int> &phoneNumber){
    mysql_query(conn, "START TRANSACTION");

    string query = "INSERT INTO Members(MemberID,name,DOB) VALUES (" + to_string(memberId) + ",'" + name + "','" + dob + "');";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }
    for(auto num:phoneNumber){
        query = "INSERT INTO phoneno(MemberID,Number) VALUES (" + to_string(memberId) + "," + to_string(num) + ");";
        if (mysql_query(conn, query.c_str())){
            cout << mysql_error(conn) << endl;
            mysql_query(conn, "ROLLBACK");
            return false;
        }
    }

    mysql_query(conn, "COMMIT");
    cout<<"Successfully added in db"<<endl;
    return true;
}

bool DBCDOperation::removeMember(const unsigned long int &memberId){
    string query = "SELECT 1 FROM IssueRecords WHERE MemberID = " + to_string(memberId) + ";";
    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(exists){
        cout<<"cant remove from the db this member have some issued books"<<endl;
        return false;
    }

    query = "DELETE FROM members WHERE MemberID=" + to_string(memberId) + ";";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully removed from db"<<endl;
    return true;
}

bool DBCDOperation::addCategory(const string &categoryname,const unsigned long int &categoryID){
    string query;
    if(categoryID == ULONG_MAX){
        query = "INSERT INTO categories(`categoryName`) VALUES ('" + categoryname + "');";
    }
    else{
        query = "INSERT INTO categories(`categoryID`,`categoryName`) VALUES (" + to_string(categoryID) + ",'" + categoryname + "');";
    }
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully added in db"<<endl;
    return true;
}

bool DBCDOperation::removeCategory(const unsigned long int &categoryID){
    string query = "SELECT 1 "
                "FROM Books b "
                "JOIN BookCopies bc ON b.bookID = bc.bookID "
                "JOIN IssueRecords ir ON bc.BookCopyID = ir.BookCopyID "
                "WHERE b.categoryID = " + to_string(categoryID) +
                " LIMIT 1;";

    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(exists){
        cout<<"cant remove from the db this category book is taken by someone"<<endl;
        return false;
    }

    query = "DELETE FROM categories WHERE categoryID=" + to_string(categoryID) + ";";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully removed from db"<<endl;
    return true;
}

bool DBCDOperation::addAuthor(const string &authorname,const unsigned long int &authorID){
    string query;
    if(authorID == ULONG_MAX){
        query = "INSERT INTO authors(`authorName`) VALUES ('" + authorname + "');";
    }
    else{
        query = "INSERT INTO authors(`authorID`,`authorName`) VALUES (" + to_string(authorID) + ",'" + authorname + "');";
    }
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully added in db"<<endl;
    return true;
}

bool DBCDOperation::removeAuthor(const unsigned long int &authorID){
    string query = "SELECT 1 "
            "FROM Books b "
            "JOIN BookCopies bc ON b.bookID = bc.bookID "
            "JOIN IssueRecords ir ON bc.BookCopyID = ir.BookCopyID "
            "WHERE b.authorID = " + to_string(authorID) +
            " LIMIT 1;";

    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(exists){
        cout<<"cant remove from the db this author book is taken by someone"<<endl;
        return false;
    }

    query = "DELETE FROM authors WHERE authorID=" + to_string(authorID) + ";";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully removed from db"<<endl;
    return true;
}

bool DBCDOperation::addBook(const string &Title,const unsigned long int &Quantity,const unsigned long int &authorID,const unsigned long int &categoryID,const unsigned long int &bookID){
    string query;
    if(bookID == ULONG_MAX){
        query = "INSERT INTO Books(`Title`,`Quantity`,`Avaliblequantity`,`authorID`,`categoryID`) VALUES ('" + Title + "'," + to_string(Quantity) + "," + to_string(Quantity) + "," + to_string(authorID) + "," + to_string(categoryID) +");";
    }
    else{
        query = "INSERT INTO Books(`bookID`,`Title`,`Quantity`,`Avaliblequantity`,`authorID`,`categoryID`) VALUES (" + to_string(bookID) + ",'" + Title + "'," + to_string(Quantity) + "," + to_string(Quantity) + "," + to_string(authorID) +"," + to_string(categoryID) +");";
    }
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully added in db"<<endl;
    return true;
}

bool DBCDOperation::removeBook(const unsigned long int &bookID){
    string query = "SELECT 1 "
        "FROM Books b "
        "JOIN BookCopies bc ON b.bookID = bc.bookID "
        "JOIN IssueRecords ir ON bc.BookCopyID = ir.BookCopyID "
        "WHERE b.bookID = " + to_string(bookID) +
        " LIMIT 1;";

    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(exists){
        cout<<"cant remove from the db this book is taken by someone"<<endl;
        return false;
    }
    
    query = "DELETE FROM Books WHERE bookID=" + to_string(bookID) + ";";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"Successfully removed from db"<<endl;
    return true;
}

bool DBCDOperation::addBookCopy(const unsigned long int & BookCopyID,const unsigned long int &bookID){
    mysql_query(conn, "START TRANSACTION");
    string query = "INSERT INTO BookCopies(`BookCopyID`,`bookID`) VALUES(" + to_string(BookCopyID) + "," + to_string(bookID) + ");";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }
    query = "UPDATE Books SET Quantity = Quantity + 1, Avaliblequantity = Avaliblequantity + 1 WHERE bookID = " + to_string(bookID) + ";";
    
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    mysql_query(conn, "COMMIT");
    cout<<"Successfully added in db"<<endl;
    return true;            
}

bool DBCDOperation::addBookWithCopies(const string &Title,const unsigned long int &Quantity,const unsigned long int &authorID,const unsigned long int &categoryID, const unsigned long int &bookID,const vector<unsigned long int> &copyIDs) {
    mysql_query(conn, "START TRANSACTION");

    string query;
    if (bookID == ULONG_MAX) {
        query = "INSERT INTO Books(`Title`,`Quantity`,`Avaliblequantity`,`authorID`,`categoryID`) VALUES ('" + 
                Title + "'," + to_string(Quantity) + "," + to_string(Quantity) + "," + 
                to_string(authorID) + "," + to_string(categoryID) + ");";
    } else {
        query = "INSERT INTO Books(`bookID`,`Title`,`Quantity`,`Avaliblequantity`,`authorID`,`categoryID`) VALUES (" + 
                to_string(bookID) + ",'" + Title + "'," + to_string(Quantity) + "," + 
                to_string(Quantity) + "," + to_string(authorID) + "," + to_string(categoryID) + ");";
    }

    if (mysql_query(conn, query.c_str())) {
        cout << "Error adding book: " << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    unsigned long int targetBookID = bookID;
    if (targetBookID == ULONG_MAX) {
        targetBookID = mysql_insert_id(conn);
    }

    for (auto copyID : copyIDs) {
        string copyQuery = "INSERT INTO BookCopies(`BookCopyID`,`bookID`) VALUES(" + 
                           to_string(copyID) + "," + to_string(targetBookID) + ");";
        
        if (mysql_query(conn, copyQuery.c_str())) {
            cout << "Error adding BookCopyID " << copyID << ": " << mysql_error(conn) << endl;
            cout << "Transaction aborted. Rolling back changes...\n";
            mysql_query(conn, "ROLLBACK");
            return false;
        }
    }
    mysql_query(conn, "COMMIT");
    cout << "Successfully added book and all " << copyIDs.size() << " copies to DB!" << endl;
    return true;
}

bool DBCDOperation::removeBookCopy(const unsigned long int &BookCopyID){
    mysql_query(conn, "START TRANSACTION");

    string query = "SELECT 1 FROM IssueRecords WHERE BookCopyID = " + to_string(BookCopyID) + ";";
    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(exists){
        cout<<"cant remove from the db this book is taken by someone"<<endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    query ="UPDATE Books b "
        "JOIN BookCopies bc ON b.bookID = bc.bookID "
        "SET b.Quantity = b.Quantity - 1, "
        "    b.Avaliblequantity = b.Avaliblequantity - 1 "
        "WHERE bc.BookCopyID = " + to_string(BookCopyID) + ";";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    query = "DELETE FROM BookCopies WHERE BookCopyID=" + to_string(BookCopyID) + ";";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    mysql_query(conn, "COMMIT");
    cout<<"Successfully removed from db"<<endl;
    return true;
}

bool DBCDOperation::addIssueBook(const unsigned long int &MemberID,const unsigned long int &BookCopyID,const string &issuedOn){    
    mysql_query(conn, "START TRANSACTION");

    string query = "SELECT Avaliblequantity "
                    "FROM Books "
                    "WHERE bookID = ("
                    "SELECT bookID FROM BookCopies WHERE BookCopyID = " + to_string(BookCopyID) +
                    ");";

    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    int availableQuantity = -1;

    if (result != NULL) {
        MYSQL_ROW row = mysql_fetch_row(result);

        if (row != NULL) {
            availableQuantity = atoi(row[0]);   // first column
        }

        mysql_free_result(result);
    }

    if (availableQuantity <= 0) {
        mysql_query(conn, "ROLLBACK");
        cout << "Book Not Available" << endl;
        return false;
    }

    query = "INSERT INTO IssueRecords(`MemberID`,`BookCopyID`,`issuedOn`) VALUES(" + to_string(MemberID) + "," + to_string(BookCopyID) +",'" +issuedOn + "');";
    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }
    query = "UPDATE Books set Avaliblequantity = Avaliblequantity - 1 WHERE bookID = (SELECT bookID FROM BookCopies WHERE BookCopyID = " + to_string(BookCopyID) + ");"; 

    if (mysql_query(conn, query.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    mysql_query(conn, "COMMIT");
    cout<<"Successfully added in db"<<endl;
    return true;  
}

bool DBCDOperation::removeIssueBook(const unsigned long int &BookCopyID){
    mysql_query(conn, "START TRANSACTION");

    string query = "SELECT 1 FROM IssueRecords WHERE BookCopyID=" + to_string(BookCopyID) + ";";
    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(!exists){
        cout<<"That book never issued"<<endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }
    query = "DELETE FROM IssueRecords WHERE BookCopyID=" + to_string(BookCopyID) + ";";
    if (mysql_query(conn, query.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    query = "UPDATE Books set Avaliblequantity = Avaliblequantity + 1 WHERE bookID = (SELECT bookID FROM BookCopies WHERE BookCopyID = " + to_string(BookCopyID) + ");"; 

    if (mysql_query(conn, query.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    mysql_query(conn, "COMMIT");
    cout<<"Successfully removed from db"<<endl;
    return true;
}
