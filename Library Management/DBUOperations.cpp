#include"DBUOperations.hpp"

DBUOperation::DBUOperation(MYSQL* pconn):conn(pconn){}

bool DBUOperation::updateAuthor(const string& authorName,const unsigned long int &authorID){
    const string query = "UPDATE authors SET authorName = '" + authorName + "' WHERE authorID = " + to_string(authorID) + ";"; 

    if (mysql_query(conn, query.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
        return false;
    }
    cout<<"DB update successfully"<<endl;
    return true;
}

bool DBUOperation::updateCategory(const string &categoryName,const unsigned long int &categoryID){
    const string query = "UPDATE categories SET categoryName = '" + categoryName + "' WHERE categoryID = " + to_string(categoryID) + ";"; 

    if (mysql_query(conn, query.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
        return false;
    }
    cout<<"DB update successfully"<<endl;
    return true;
}

bool DBUOperation::updatePhoneNo(const unsigned long int &MemberID,vector<unsigned long long int> &PhoneNumber){
    mysql_query(conn, "START TRANSACTION");
    string query = "SELECT 1 FROM PhoneNo WHERE MemberID = " + to_string(MemberID) + ";";
    mysql_query(conn, query.c_str());
    MYSQL_RES* result = mysql_store_result(conn);

    bool exists = false;
    if (result) {
        exists = (mysql_fetch_row(result) != nullptr);
        mysql_free_result(result);
    }
    if(!exists){
        cout<<"MemberID does not exists"<<endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    query = "DELETE from PhoneNo WHERE MemberID = " + to_string(MemberID) + ";";
    if (mysql_query(conn, query.c_str())) {
        cout << "Error: " << mysql_error(conn) << endl;
        mysql_query(conn, "ROLLBACK");
        return false;
    }

    for(auto num:PhoneNumber){
        query = "INSERT INTO phoneno(MemberID,Number) VALUES (" + to_string(MemberID) + "," + to_string(num) + ");";
        if (mysql_query(conn, query.c_str())){
            cout << mysql_error(conn) << endl;
            mysql_query(conn, "ROLLBACK");
            return false;
        }
    }

    mysql_query(conn, "COMMIT");
    cout<<"DB update successfully"<<endl;
    return true;
}

bool DBUOperation::updateBook(const unsigned long int bookID,const string &Title,const unsigned long int &authorID,const unsigned long int &categoryID){
    string query = "UPDATE Books SET Title = '" + Title + "'";
    if(authorID != ULONG_MAX){
        query = query + ","  + "authorID = " + to_string(authorID);
    }
    if(categoryID != ULONG_MAX){
        query =  query + "," + "categoryID = " + to_string(categoryID);
    }
    query = query + " WHERE bookID = " + to_string(bookID) + ";";

    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"DB update successfully"<<endl;
    return true;
}

bool DBUOperation::updateMember(const unsigned long int MemberID,const string &name,const string &DOB){
    string query = "UPDATE Members SET name = '" + name + "', DOB = '" + DOB + "' WHERE MemberID = " + to_string(MemberID) + ";";

    if (mysql_query(conn, query.c_str())){
        cout << mysql_error(conn) << endl;
        return false;
    }
    cout<<"DB update successfully"<<endl;
    return true;
}
