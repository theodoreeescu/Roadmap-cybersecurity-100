#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
using namespace std;

void createBaseline() {
    char byte1;
    ifstream file1("E:/Projects/011/hello.txt", ios::binary);
    
    if(!file1.is_open()) {
        cout << "[!] Reading file cannot be opened!\n";
        return;
    }

    if (filesystem::exists("E:/Projects/011/baseline.txt")) {
        cout << "[!] Baseline already exists!\n";
        return;
    }

    ofstream file2("E:/Projects/011/baseline.txt", ios::binary);

    if (!file2.is_open()) {
        cout << "[!] Baseline file cannot be opened!\n";
        return;
    }


    while(file1.get(byte1)) {
        file2 << byte1;
    }

    file2.close();

    if (!file1.eof()) {
        cout << "[!] The copy procces didn't reached the end\n";
        return;
    }
    else if (file1.bad()) {
        cout << "[!] An I/O error occured while trying to copy the file!\n";
        return;
    }
    else if (file2.fail()) {
        cout << "[!] The writing procedure occured an error!\n";
        return;
    }

    cout << "[+] Baseline created!\n";
}

void checkIntegrity() {
    char byte1;
    char byte2;

    ifstream file1("E:/Projects/011/hello.txt", ios::binary);
    if (!file1.is_open()) {
        cout << "[!] Original file couldn't be opened!\n";
        return;
    }

    ifstream file2("E:/Projects/011/baseline.txt", ios::binary);
    if (!file2.is_open()) {
        cout << "[!] The baseline file couldn't be opened!\n";
        return;
    }

    while (true) {
        bool read1 = static_cast<bool>(file1.get(byte1));
        bool read2 = static_cast<bool>(file2.get(byte2));

        if (file1.bad()) {
            cout << "[!] I/O Error occured in original file!\n";
            return;
        }
            else if (file2.bad()) {
                cout << "[!] I/O Error occured in baseline file!\n";
            return;
        }

        if (!read1 && !file1.eof()) {
                cout << "[!] EOF Error in the original file!\n";
                return;
            }
            else if (!read2 && !file2.eof()) {
                cout << "[!] EOF Error in baseline file!\n";
                return;
            }

        if (read1 && read2) {
            if (byte1 != byte2) {
                cout << "[!] The original file have been modified!\n";
                return;
            }
        }
        else if (!read1 && !read2) {
            cout << "[!] No anomaly found!\n";
            break;
        }
            else if (read1 != read2) {
                    cout << "[!] Length mismatch!, file have been modified\n";
                    return;
                }
        } 
}

void menu() {
    string choice;
    cout << "======= CTPT01 File Integrity =======\n";
    cout << "[1] Create Baseline file\n";
    cout << "[2] Check file integrity\n";
    cout << "[0] Exit\n";

    while (true) {
        cout << "Choice: ";

        if (!getline(cin >> ws, choice)) {
            cout << "[!] Invalid input stream closed or failed!\n";
            return;
        }

        if (choice == "1") {
            createBaseline();
        }
        else if (choice == "2") {
            checkIntegrity();
        }
        else if (choice == "0") {
            return;
        }
        else {
            cout << "[!] Invalid input!\n";
        }
    }
}

int main () {
    menu();
}