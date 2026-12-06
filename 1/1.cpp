#include <iostream>
#include <random>
#include <string>
using namespace std;

void pgen() {
    random_device rd;
    
    string lmici = "abcdefghijklmnopqrstuvwxyz";
    string lmari = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int num[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    string simb = "!@#$%^&*()-=][";
    int n = sizeof(num) / sizeof(num[0]);
    
    mt19937 gen(rd());
    
    uniform_int_distribution<size_t> dist_mici(0, lmici.size() - 1);
    uniform_int_distribution<size_t> dist_mari(0, lmari.size() - 1);
    uniform_int_distribution<size_t> dist_num(0, n - 1);
    uniform_int_distribution<size_t> dist_simb(0, simb.size() - 1);
    uniform_int_distribution<size_t> dist_cat(0, 3);
    
    cout << "|| PASSWORD GENERATOR ||\n";
    
    cout << "Password length (minimum 7 characters long): ";
    int pleng;
    
    while (true) {
        cin >> pleng;
        if (pleng <= 6) {
            cout << "Minimum 7 characters long!\n";
            cout << "Password length (minimum 7 characters long): ";
        }
        if (pleng > 50) {
            cout << "Maximum 50 characters long!\n";
            cout << "Password length (minimum 7 characters long): ";
        }
        else if (pleng > 6) {
            break;
        }
    }
    
    for (int i = 0; i < pleng; i++) {
        int cat = dist_cat(gen);
        
        switch (cat) {
        case 0:
            cout << lmici[dist_mici(gen)];
            break;
        case 1:
            cout << lmari[dist_mari(gen)];
            break;
        case 2: 
            cout << num[dist_num(gen)];
            break;
        case 3: 
            cout << simb[dist_simb(gen)];
            break;
       }
    }
    
}


int main() {
    pgen();
}