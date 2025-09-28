#include <iostream>
using namespace std;
#include <vector>

struct User {
    string username;
    string password;
    vector<string> permission;      // Authorization role:"admin", "editor", "viewer"
    User* next;

    User(const string& u, const string& p, const vector<string>& perm = {"view"}) {
        username = u;
        password = p;
        permission = perm;
        next = nullptr;
    }
};

bool insertUser(User*& head, const string& username, const string& password, const vector<string>& permission = {"view"});
bool authorize(User* head, const string& username, const string& action);


int main() {
        vector<string> permission = {"view", "edit", "create"};

        User* head = new User("Dayne", "Ballerz", {"view"});
         head->next = new User("Wayne", "Ballerz");
         head->next->next = new User("Clint", "ffghhiie", {"edit"});
         
         string username = "Dayne";
        string action = "view";


        cout << (authorize(head, username, action) ? "Authorized" : "Denied") << endl;
        return 0;
}

bool insertUser(User* head, const string& username, const string& password, const vector<string>& permission = {"view"}) {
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
    current->next = new User(username, password, permission);

    return true;
}

bool authorize(User* head, const string& username, const string& action) {
    User* current = head;
        while(current != nullptr) {
                if(current->username == username) {
                        for(int i = 0; i < 3; i++) {
                        if(current->permission[i] == action) {
                                return true;
                                }
                        }
                }
                current = current->next;
        }
        return false;
}

