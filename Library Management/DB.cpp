#include "DB.hpp"
#include<iostream>
#include<fstream>

bool Db::dbflag = true;
map<string,string> Db::ENV;
Db::Db(MYSQL *conn){
    const char *query[7];
    query[0] = createAuthor;
    query[1] = createCategories;
    query[2] = createBooks;
    query[3] = createBooksCopies;
    query[4] = createMembers;
    query[5] = createPhoneNo;
    query[6] = createIssueRecords;
    mysql_query(conn, "START TRANSACTION");

    if (mysql_query(conn, createDb)){
        cout << mysql_error(conn) << endl;
        dbflag = false;
        mysql_query(conn, "ROLLBACK");
        return;
    }
    if (mysql_select_db(conn, "library")){
        cout << mysql_error(conn) << endl;
        dbflag = false;
        mysql_query(conn, "ROLLBACK");
        return;
    }
    for (int i = 0; i < 7; i++){
        if (mysql_query(conn, query[i]))
        {
            cout << mysql_error(conn) << endl;
            dbflag = false;
            mysql_query(conn, "ROLLBACK");
            return;
        }
    }
    mysql_query(conn, "COMMIT");
}


void Db::loadENV(const string & filename){
    ifstream file(filename);
    string line;

    while (getline(file, line)){
        int pos = line.find('=');

        if (pos == string::npos) continue;
        string key = line.substr(0, pos);
        string value = line.substr(pos + 1);

        ENV[key] = value;
    }

}