#include <iostream>
#include <vector>
using namespace std;

struct User {
    string username;
    string password;
    vector<string> permissions;  // replaces role
    User* next;

    // Constructor: accepts a list of permissions, default {"view"}
    User(const string& u, const string& p, const vector<string>& perms = {"view"}) {
        username = u;
        password = p;
        permissions = perms;
        next = nullptr;
    }
};

void addUser(User*& head, const string& username, const string& password, const vector<string>& perms = {"view"});
User* authenticate(User* head, const string& username, const string& password);
bool authorize(User* user, const string& action);

int main() {
    User* head = nullptr;

    // Add users with permissions
    addUser(head, "amber", "123", {"create","read","update","delete"});
    addUser(head, "bobby", "123", {"create","read","update"});
    addUser(head, "kelly", "123");  // defaults to {"view"}

    // Authenticate Amber
    User* user = authenticate(head, "amber", "123");

    if (user) {
        cout << user->username << " permissions: ";
        for (const string& p : user->permissions) cout << p << " ";
        cout << endl;

        cout << "Delete: " << (authorize(user, "delete") ? "Allowed" : "Denied") << endl;
        cout << "Read:   " << (authorize(user, "read")   ? "Allowed" : "Denied") << endl;
    } else {
        cout << "Authentication failed.\n";
    }

    return 0;
}


// Add user to the beginning of the list
void addUser(User*& head, const string& username, const string& password, const vector<string>& perms = {"view"}) {
    User* newUser = new User(username, password, perms);
    newUser->next = head;
    head = newUser;
    cout << "User '" << username << "' added successfully.\n";
}


// Authentication: Who are you?
User* authenticate(User* head, const string& username, const string& password) {
    User* current = head;
    while (current != nullptr) {
        if (current->username == username && current->password == password) {
            cout << "Authentication successful for " << username << endl;
            return current; // return pointer to the authenticated user
        }
        current = current->next;
    }
    cout << "Authentication failed for " << username << endl;
    return nullptr;
}

// Authorization: What are you allowed to do?
bool authorize(User* user, const string& action) {
    if (user == nullptr) return false;

    for (const string& perm : user->permissions) {
        if (perm == action) {
            return true;  // action allowed
        }
    }
    return false;  // action not found, or permissions empty
}
