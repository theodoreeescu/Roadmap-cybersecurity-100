#include <iostream>
#include <random>
#include <cctype> 
#include <string>
using namespace std;

string parola;
bool lmari = false;
bool lmici = false;
bool simb = false;
bool num = false;
int scor = 0;
string scorfinal;
 
void passchecker() {
    for (int i = 0; i < parola.length(); i++) {
        if (isupper(parola[i])) { 
            lmari = true;
        } 
    }
    
    for (int x = 0; x < parola.length(); x++) {
        if (islower(parola[x])) {
            lmici = true;
        }
    }
    
    for (int y = 0; y < parola.length(); y++) {
        if (isdigit(parola[y])) {
            num = true;
        }
    }
    
    for (int z = 0; z < parola.length(); z++) {
        if (ispunct(parola[z])) {
            simb = true;
        }
    }
}

void passstrong() {
    if (lmari == true) {
        scor += 2;
    }
    if (lmici == true) {
        scor += 1;
    }
    if (num == true) {
        scor += 2;
    }
    if (simb == true) {
        scor += 2;
    }
    if (parola.length() > 6) {
        scor += 1;
    }
    if (parola.length() > 12) {
        scor+= 2;
    }
}

void scorfin() {
    if (scor <= 2 && scor > 0) {
        scorfinal = "Weak password\n";
    }
    if (scor <= 4 && scor > 2) {
        scorfinal = "Medium password\n";
    }
    if (scor <= 6 && scor > 4) {
        scorfinal = "Strong password\n";
    }
    if (scor <= 10 && scor > 6) {
        scorfinal = "Very Strong password\n";
    }
}

void passmenu() {
    cout << "\n";
    cout << "Uppercase letters: " << boolalpha << lmari << "\n";
    cout << "Lowercase letters: " << boolalpha << lmici << "\n";
    cout << "Numbers (0-9): " << boolalpha << num << "\n";
    cout << "Symbols: " << boolalpha << simb << "\n";
    cout << "Password strength: " << scorfinal << "\n";
}


int main() {
     cout << "|| Password strength checker ||\n";
     cout << "Enter password: ";
     cin >> parola;
     passchecker(); 
     passstrong();
     scorfin();
     passmenu();
}