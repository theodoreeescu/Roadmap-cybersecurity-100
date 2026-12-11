#include <iostream>
#include <string>
#include <cctype>
using namespace std;


void encrypter() {
    int trans;
    int shift;
    int bcipher;
    string cipher;
    string mesaj;

    cout << "============== CAESAR CIPHER v1.0 ===============\n";

    cout << "Enter message: ";
    getline(cin, mesaj);
    cout << "\n";


    while (true) {
        cout << "Enter shift for encryption: ";
        cin >> shift;
        cout << "\n";
        if (shift > 25 || shift < 1) {
            cout << "[-] Invalid shift!\n";
            cout << "[!] Shift must be between 1 and 25!\n";
        }
        else {
            break;
        }
    }


    for (int i = 0; i < mesaj.length(); i++) {
        trans = static_cast<int>(mesaj[i]);
        if (isupper(mesaj[i])) {
            bcipher = (trans - 65 + shift) % 26 + 65;
            cipher += static_cast<char>(bcipher);
        }
        else if (islower(mesaj[i])) {
            bcipher = (trans - 97 + shift) % 26 + 97;
            cipher += static_cast<char>(bcipher);
        }
        else {
            cipher += mesaj[i];
        }

    }


    cout << "-------------- ENCRYPTION RESULT --------------\n";
    cout << "\n";
    cout << "Original message: " << mesaj << "\n";
    cout << "Shift key: " << shift << "\n";
    cout << "Encrypted message: " << cipher << "\n";
    cout << "[+] Encryption succesful.\n";
}


int main() {
    encrypter();
}