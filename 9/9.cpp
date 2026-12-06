#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
using namespace std;

void encoder() {
    string text;

    int houtput;
    string output;

    cout << "Enter Text: ";
    
    getline(cin >> ws, text);
    stringstream ss;

    cout << "Encoded text: " << output;
    for (int i = 0; i < text.length(); i++) {
        houtput = static_cast<int>(text[i]);
        cout << uppercase << hex << houtput << " ";
        
    }
    
}

void decoder() {
    string text2;
    int boutput;
    string output;
    string clean;

    cout << "Enter encoded text: ";
    getline (cin >> ws, text2);

    for (int x = 0; x < text2.length(); x++ ) {
        if (!isspace(text2[x])) {
            clean += text2[x];
        }
    }

    for (int i = 0; i < clean.length(); i += 2) {
        stringstream ss;
        string pair = clean.substr(i, 2);
        ss << pair;
        ss >> hex >> boutput;
        output += static_cast<char>(boutput);
    }
    cout << "Decoded text: " << output;

}

void menu() {
    int choice;
    cout << " == LUPIN HEX ENCODER ==  \n";

    cout << "[1] Encoder\n";
    cout << "[2] Decoder\n";
    cin >> choice;
    while (true) {
    if (choice == 1) {
        encoder();
        break;
    }
    else if (choice == 2) {
        decoder();
        break;
    }
    else {
        cout << "Enter a valid choice! \n";
    }
}
    
}


int main() {
    menu();
}