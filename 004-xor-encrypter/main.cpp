#include <iostream>
#include <string> 
#include <sstream> 
using namespace std;

int key;
int ascii;
int boutput;

string mesaj;
string output;

int doutput;
string decrypted;

void encrypter() {
    cout << "Enter message: ";
    getline(cin >> ws, mesaj);
    
    cout << "\n"; 
    
    cout << "Enter key: ";
    cin >> key;
    
    cout << "\n"; 
    
    for (int i = 0; i < mesaj.length(); i++) {
        ascii = static_cast<int>(mesaj[i]);
        boutput = ascii ^ key;
        output += to_string(boutput) + " ";
    }
    
    cout << output << endl; 
}

void decrypter() {
    string encrypted;
    cout << "Enter encrypted message: ";
    getline(cin >> ws, encrypted);
    cout << "\n";
    
    cout << "Enter Key: ";
    cin >> key;
    cout << "\n"; 
    
    int number;
    
    stringstream ss(encrypted);
    while (ss >> number) {
        doutput = number ^ key;
        char character = static_cast<char>(doutput);
        decrypted += character;
    }
    cout << decrypted;
} 

void menu() {

    cout << "======= LUPin Encrypter v1.0 =======\n";
    cout << "[1] Encrypter\n";
    cout << "[2] Decrypter\n";
    
    while (true) {
    string choice;
    cout << "Menu: ";
    cin >> choice;
    cout << "\n";
    
      if (choice == "1") {
        encrypter();
        break;
    }
    else if (choice == "2") {
        decrypter();
        break;
    }
    else {
        cout << "[!] Invalid Choice\n";
    }
   }
   
}  


 
int main() {
    menu();
}