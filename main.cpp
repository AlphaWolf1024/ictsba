#include <iostream>
#include <string>
#include <vector>
#include "sqlite3.h"

using namespace std;

int addPerformerRecord(sqlite3* db, const string& name, int age, const string& category, int pplnum, int score) {//no use sprintf cuz sqlinjection prevention
    
    const char* sql = "INSERT INTO PERFORMERS (NAME,AGE,CATEGORY,PPLNUM,SCORE) VALUES (?, ?,?,?,?);";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);//-1 is auto calculate length

    // The index starts at 1 for the first '?'
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);//functoin might clear mem data pointing to the string so need transient to let sqlite make own copy to prevent it running sql statemnt after function destroyed
    sqlite3_bind_int(stmt, 2, age);
    sqlite3_bind_text(stmt, 3, category.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 4, pplnum);
    sqlite3_bind_int(stmt, 5, score);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    return 0;   
}



int readDB(sqlite3* db) {
    cout << "__start__"<<endl;
    sqlite3_stmt* stmt;
    const char * sql = "SELECT * FROM PERFORMERS ;";

    sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);

    while (sqlite3_step(stmt) == SQLITE_ROW) { //when sclite3step return "SQLITE_DONE" stops

        int id = sqlite3_column_int(stmt, 0);
        const char* name = (const char*)sqlite3_column_text(stmt, 1);
        int age = sqlite3_column_int(stmt, 2);
        const char* category = (const char*)sqlite3_column_text(stmt, 3);
        int pplnum = sqlite3_column_int(stmt, 4);
        int score = sqlite3_column_int(stmt, 5);
        cout << "{\"id\":" << id << ", \"name\": \"" << name << "\", \"age\": " << age << ", \"category\": \"" << category << "\", \"pplnum\": " << pplnum << ", \"score\": " << score << "}\n";
        cout << flush;
    }

    sqlite3_finalize(stmt); //clearuo
    cout << "__end__"<<endl;
    return 0;
}

int main() {
    sqlite3* db;
    char* err_msg = 0;
    int rc;
    rc = sqlite3_open("./A.db", &db);

    if (rc) { //err handling
        cerr << sqlite3_errmsg(db) << endl;
        return 0;
    }
    //create database sql
    /*const char* sql_create = "CREATE TABLE IF NOT EXISTS PERFORMERS("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "NAME TEXT NOT NULL,"
        "AGE INT NOT NULL,"
        "CATEGORY TEXT NOT NULL,"
        "PPLNUM INT NOT NULL,"
        "SCORE INT"
        ");";

    rc = sqlite3_exec(db, sql_create, 0, 0, &err_msg);
    */

    //add dummy  records

    //addPerformerRecord(db, "Alec", 10, "Strings", 23, 70);

    //

    //create statement
    int option;
    while (1) {
        cin >> option;
        switch (option){
            case 0:
                readDB(db);
                break;
            case 1:
                string cacheName="n";
                int cacheAge;
                string cacheCat="n";
                int cacheGPpplNum;
                int cacheRating;
                cin >> cacheName;
                cin >> cacheAge; 
                cin >> cacheCat;
                cin >> cacheGPpplNum >> cacheRating;
                addPerformerRecord(db, cacheName, cacheAge, cacheCat, cacheGPpplNum, cacheRating);
                break;  
        }
    }

    sqlite3_close(db);
    return 0;
}