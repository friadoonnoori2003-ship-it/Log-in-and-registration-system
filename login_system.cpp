// ─────────────────────────────────────────
//  LOGIN & REGISTRATION SYSTEM — C++
// ─────────────────────────────────────────
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <functional>
using namespace std;

const string DB = "users.dat";

// Simple hash → hex string
string hashPass(const string& p) {
    ostringstream oss;
    oss << hex << hash<string>{}(p);
    return oss.str();
}

bool userExists(const string& user) {
    ifstream f(DB);
    string line, u;
    while (getline(f, line))
        if (istringstream(line) >> u && u.substr(0, u.find(':')) == user)
            return true;
    return false;
}

bool saveUser(const string& user, const string& pass) {
    ofstream f(DB, ios::app);
    if (!f) return false;
    f << user << ":" << hashPass(pass) << "\n";
    return true;
}

string getHash(const string& user) {
    ifstream f(DB);
    string line;
    while (getline(f, line)) {
        auto sep = line.find(':');
        if (line.substr(0, sep) == user)
            return line.substr(sep + 1);
    }
    return "";
}

void registerUser() {
    string user, pass, confirm;
    cout << "\n── REGISTER ──\n";

    cout << "Username (3-20, letters/digits/_): ";
    cin >> user;
    if (user.size() < 3 || user.size() > 20) { cout << "[!] Invalid username.\n"; return; }
    for (char c : user) if (!isalnum(c) && c != '_') { cout << "[!] Bad characters.\n"; return; }
    if (userExists(user)) { cout << "[!] Username taken.\n"; return; }

    cout << "Password (min 6 chars): ";
    cin >> pass;
    if (pass.size() < 6) { cout << "[!] Too short.\n"; return; }

    cout << "Confirm password: ";
    cin >> confirm;
    if (pass != confirm) { cout << "[!] Passwords don't match.\n"; return; }

    cout << (saveUser(user, pass) ? "\n✔ Registered! Welcome, " + user + "!\n"
                                  : "\n✘ Error saving user.\n");
}

void loginUser() {
    string user, pass;
    cout << "\n── LOGIN ──\n";
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;

    string stored = getHash(user);
    if (stored.empty())       cout << "\n✘ User not found.\n";
    else if (stored == hashPass(pass)) cout << "\n✔ Welcome back, " + user + "!\n";
    else                      cout << "\n✘ Wrong password.\n";
}

int main() {
    int ch;
    do {
        cout << "\n╔══════════════════════╗\n"
                "║  Auth System  ║\n"
                "╚══════════════════════╝\n"
                " 1. Register\n 2. Login\n 0. Exit\n> ";
        cin >> ch;
        if (ch == 1) registerUser();
        else if (ch == 2) loginUser();
    } while (ch != 0);
    cout << "\nGoodbye!\n";
}
