#include <iostream>
using namespace std;

struct User {
    string username;
    string password;
    string role;      // Authorization role:"admin", "editor", "viewer"
    User* next;

    User(const string& u, const string& p, const string& r = "viewer") {
        username = u;
        password = p;
        role = r;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const string& role = "viewer");
bool authorize(User* head, const string& username, const string& action);


int main() {

	return 0;
}

bool insertUser(User* head, const string& username, const string& password, const string& role = "viewer") {
User* current = head;
   while(current->next != nullptr) {
    if(current->username == username) {
        return false;
    }
        current = current->next;
   }
   if(current->username == username) {
        return false;
    }
    current->next = new User(username, password, role);

    return true;
}

bool authorize(User* head, const string& username, const string& action) {
	User* current = head;
	while(current != nullptr) {
		if(current->username == username) {
			if(current->role == "admin") {
			return true;
			} else if(current->role == "editor") {
			return action == "view" || action == "edit" || action == "create";
			} else if(current->role == "viewer") {
			return action == "view";
			} else
			cout << "access denied..." << endl;
			return false;
		}
		current = current->next;
	}
	return false;
}
