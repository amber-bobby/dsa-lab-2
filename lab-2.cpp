#include <iostream>
using namespace std;

struct User {
    string username;
    string password;
    string role;      // "admin", "editor", "viewer"
    User* next;

    User(const string& u, const string& p, const string& r = "viewer") {
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};
void addUser(User*& head, const string& username, const string& password, const string& role = "viewer");
User* authenticate(User* head, const string& username, const string& password);
bool authorize(User* user, const string& action);
