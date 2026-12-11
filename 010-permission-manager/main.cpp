#include <iostream> 
#include <string>
#include <cctype>
using namespace std;

struct var {
    const unsigned int READ = 1;
    const unsigned int WRITE = 2;
    const unsigned int EXECUTE = 4;
    const unsigned int ADMIN = 8;
    unsigned int PERMS = 0;
};

void grantPermission(var& data) {
    string choice;
    cout << "====== GRANT PERMISSION ======\n";

    cout << "[1] Read\n";
    cout << "[2] Write\n";
    cout << "[3] Execute\n";
    cout << "[4] Admin\n";


    while (true) {
        cout << "Select Permission: ";
        if (!getline(cin >> ws, choice)) {
            return;
        }

        for (int i = 0; i < choice.length(); i++) {
            choice[i] = tolower(choice[i]);
        }

        if (choice == "1" || choice == "read") {
            data.PERMS = data.PERMS | data.READ;
            cout << "[+] Permission granted!\n";
            break;
        }
        else if (choice == "2" || choice == "write") {
            data.PERMS = data.PERMS | data.WRITE;
            cout << "[+] Permission granted!\n";
            break;
        }
        else if (choice == "3" || choice == "execute") {
            data.PERMS = data.PERMS | data.EXECUTE;
            cout << "[+] Permission granted!\n";
            break;
        }
        else if (choice == "4" || choice == "admin") {
            data.PERMS = data.PERMS | data.ADMIN;
            cout << "[+] Permission granted!\n";
            break;
        }
        else {
        cout << "[!] Invalid choice!\n";
        }
    }   
}

void revokePermission(var& data) {
    string choice;
    cout << "====== REVOKE PERMISSION ======\n";

    cout << "[1] Read\n";
    cout << "[2] Write\n";
    cout << "[3] Execute\n";
    cout << "[4] Admin\n";

    while (true) {
        cout << "Select permission: ";

        if (!getline(cin >> ws, choice)) {
            return;
        }


        for (int i = 0; i < choice.length(); i++) {
            choice[i] = tolower(choice[i]);
        }


        if (choice == "1" || choice == "read") {
            data.PERMS = (~data.READ) & data.PERMS;
            cout << "[-] Permission revoked!\n";
            break;
        }

        else if(choice == "2" || choice == "write") {
            data.PERMS = (~data.WRITE) & data.PERMS;
            cout << "[-] Permission revoked!\n";
            break;
        }

        else if (choice == "3" || choice == "execute") {
            data.PERMS = (~data.EXECUTE) & data.PERMS;
            cout << "[-] Permission revoked!\n";
            break;
        }

        else if (choice == "4" || choice == "admin") {
            data.PERMS = (~data.ADMIN) & data.PERMS;
            cout << "[-] Permission revoked!\n";
            break;
        }

        else {
            cout << "[!] Invalid choice!\n";
        }
    }
}

void checkPermission(var& data) {
    string choice;
    cout << "====== CHECK PERMISSION ======\n";

    cout << "[1] Read\n";
    cout << "[2] Write\n";
    cout << "[3] Execute\n";
    cout << "[4] Admin\n";

    while (true) {
        cout << "Select permission: ";

        if (!getline(cin >> ws, choice)) {
            return;
        }


        for (int i = 0; i < choice.length(); i++) {
            choice[i] = tolower(choice[i]);
        }


        if (choice == "1" || choice == "read") {
            if ((data.PERMS & data.READ) == 1) {
                cout << "[+] GRANTED\n";
            }
            else {
                cout << "[!] REVOKED\n";
            }
            break;
        }
        else if (choice == "2" || choice == "write") {
            if ((data.PERMS & data.WRITE) == 2) {
                cout << "[+] GRANTED\n";
            }
            else {
                cout << "[!] REVOKED\n";
            }
            break;
        }
        else if (choice == "3" || choice == "execute") {
            if ((data.PERMS & data.EXECUTE) == 4) {
                cout << "[+] GRANTED\n";
            }
            else {
                cout << "[!] REVOKED\n";
            }
            break;
        }
        else if (choice == "4" || choice == "admin") {
            if ((data.PERMS & data.ADMIN) == 8) {
                cout << "[+] GRANTED\n";
            }
            else {
                cout << "[!] REVOKED\n";
            }
            break;
        }
        else {
            cout << "[!] Invalid Choice\n";
        }
    }
}

void listPermissions(var& data) {
    cout << "====== USER PERMISSIONS ======\n"; 
    
    if ((data.PERMS & data.READ) == 1) {
        cout << "[READ]     GRANTED\n";
    }
    else {
        cout << "[READ]     REVOKED\n";
    }

    if ((data.PERMS & data.WRITE) == 2) {
        cout << "[WRITE]     GRANTED\n";
    }
    else {
        cout << "[WRITE]     REVOKED\n";
    }

    if ((data.PERMS & data.EXECUTE) == 4) {
        cout << "[EXECUTE]     GRANTED\n";
    }
    else {
        cout << "[EXECUTE]     REVOKED\n";
    }

    if ((data.PERMS & data.ADMIN) == 8) {
        cout << "[ADMIN]     GRANTED\n";
    }
    else {
        cout << "[ADMIN]     REVOKED\n";
    }

    cout << "Permission value: " << data.PERMS << "\n";
}

void menu(var& data) {
    string choice;
    cout << "====== CTPT01 Permission Manager v1.0 ======\n";

    while (true) {
        cout << "\n";
        cout << "[1] Grant Permission\n";
        cout << "[2] Revoke Permission\n";
        cout << "[3] Check Permissions\n";
        cout << "[4] List Permissions\n";
        cout << "[5] Exit\n";
        cout << "Menu: ";
        if (!getline(cin >> ws, choice)) {
            return;
        }

        if (choice == "1") {
            grantPermission(data);
        }
        else if (choice == "2") {
            revokePermission(data);
        }
        else if (choice == "3") {
            checkPermission(data);
        }
        else if (choice == "4") {
            listPermissions(data);
        }
        else if (choice == "5") {
           return; 
        }
        else {
            cout << "[!] Invalid choice\n";
        }
 
    }

}

int main() {
    var data;
    menu(data);
}