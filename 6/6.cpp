#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// encrypter ul care functioneaza cu cheile basic 5, 8 (a, b)

void encrypter() {
    string mesaj;
    int brute;
    int boutput;
    int keya;
    int keyb;
    int reva;
    int ascii;
    string output;
    string foutput;
    
    cout << "Enter text to encrypt: ";
    getline(cin >> ws, mesaj);
    
    for (int i = 0; i < mesaj.length(); i++) {
        if (isupper(mesaj[i])) {
            brute = static_cast<int>(mesaj[i]);
            boutput = brute - 65;
            keya = boutput * 5;
            keyb = keya + 8;
            reva = keyb % 26;
            ascii = reva + 65;
            output = static_cast<char>(ascii);
            foutput += output;
        }
        if (islower(mesaj[i])) {
            brute = static_cast<int>(mesaj[i]);
            boutput = brute - 97;
            keya = boutput * 5;
            keyb = keya + 8;
            reva = keyb % 26;
            ascii = reva + 97;
            output = static_cast<char>(ascii);
            foutput += output;
        }
        if (isspace(mesaj[i])) {
            foutput += " ";
        }
        if (ispunct(mesaj[i])) {
            foutput += mesaj[i];
        }
    }
 
    cout << "Encrypted text: " <<  foutput << endl;
}

// decrypter ul care functioneaza la fel ca si functia de mai sus cu cheile basic 5 si 8 (a,b)

void decrypter() {
    string mesaj;
    int brute;
    int boutput;
    int keyb;
    int aneg;
    int imod;
    int pos;
    int ascii;
    string output;
    string foutput;

    cout << "Text to decrypt: ";
    getline(cin >> ws, mesaj);

    for (int i = 0; i < mesaj.length(); i++) {
        if (isupper(mesaj[i])) {
            brute = static_cast<int>(mesaj[i]);
            boutput = brute - 65;
            keyb = boutput - 8;
            aneg = keyb + 26;
            imod = aneg * 21;
            pos = imod % 26;
            ascii = pos + 65;
            output = static_cast<char>(ascii);
            foutput += output;
        }
        if (islower(mesaj[i])) {
            brute = static_cast<int>(mesaj[i]);
            boutput = brute - 97;
            keyb = boutput - 8;
            aneg = keyb + 26;
            imod = aneg * 21;
            pos = imod % 26;
            ascii = pos + 97;
            output = static_cast<char>(ascii);
            foutput += output;
        }
        if (isspace(mesaj[i])) {
            foutput += " ";
        }
        if (ispunct(mesaj[i])) {
            foutput += mesaj[i];
        }
    }

    cout << "Decrypted text: " << foutput << endl;
}

// UI ul pt input

void menu() {
    string choice;
    cout << "|| LUPin Affine Cipher Encrypter v1.0 ||\n";
    while (true) {
        cout << "[1] Encrypter\n";
        cout << "[2] Decrypter\n";
        cin >> choice;

        if (choice == "1") {
            encrypter();
            break;
        }
        if (choice == "2") {
            decrypter();
            break;
        }
        else {
            cout << "[!] Invalid choice !\n";
        }
    }
}



int main() {
    menu(); // apelam functia
}