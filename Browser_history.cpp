#include <iostream>
#include <unordered_map>
using namespace std;

struct Node {
    string url;
    Node* prev;
    Node* next;

    Node(string link) {
        url = link;
        prev = NULL;
        next = NULL;
    }
};

class BrowserHistory {
    Node* current;

public:
    BrowserHistory(string homepage) {
        current = new Node(homepage);
    }

    void visit(string link) {
        Node* newPage = new Node(link);
        current->next = NULL;
        newPage->prev = current;
        current->next = newPage;
        current = newPage;
    }

    void back() {
        if (current->prev)
            current = current->prev;
        else
            cout << "No previous page\n";
    }

    void forward() {
        if (current->next)
            current = current->next;
        else
            cout << "No forward page\n";
    }

    void showCurrent() {
        cout << "Current Page: " << current->url << endl;
    }

    void showHistory() {
        Node* temp = current;

        while (temp->prev)
            temp = temp->prev;

        cout << "\nHistory:\n";
        while (temp) {
            if (temp == current) cout << "-> ";
            cout << temp->url << endl;
            temp = temp->next;
        }
    }
};

class User {
public:
    string username;
    size_t passwordHash;
    BrowserHistory* history;

    User(string name, string password) {
        username = name;
        passwordHash = hash<string>{}(password);
        history = new BrowserHistory("home");
    }
};

unordered_map<string, User*> users;

void registerUser() {
    string name, password;
    cout << "Choose username: ";
    cin >> name;
    cout << "Choose password: ";
    cin >> password;

    if (users.find(name) != users.end()) {
        cout << "User already exists\n";
        return;
    }

    users[name] = new User(name, password);
    cout << "Registration successful\n";
}

User* login() {
    string name, password;
    cout << "Username: ";
    cin >> name;
    cout << "Password: ";
    cin >> password;

    if (users.find(name) == users.end()) {
        cout << "User not found\n";
        return NULL;
    }

    if (users[name]->passwordHash == hash<string>{}(password)) {
        cout << "Login successful\n";
        return users[name];
    } else {
        cout << "Wrong password\n";
        return NULL;
    }
}

void browserMenu(User* user) {
    int choice;
    string link;

    do {
        cout << "\n 1.Visit\n2.Back\n3.Forward\n4.Current\n5.History\n0.Logout\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter URL: ";
            cin >> link;
            user->history->visit(link);
            break;
        case 2:
            user->history->back();
            break;
        case 3:
            user->history->forward();
            break;
        case 4:
            user->history->showCurrent();
            break;
        case 5:
            user->history->showHistory();
            break;
        }

    } while (choice != 0);
}

int main() {
    int choice;

    do {
        cout << "\n===== SYSTEM MENU =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            registerUser();
            break;
        case 2: {
            User* user = login();
            if (user) browserMenu(user);
            break;
        }
        }

    } while (choice != 0);

    return 0;
}
