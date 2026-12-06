#include <iostream>
#include <string>
#include <cstdint>
#include <cmath>
#include <cctype>
using namespace std;

struct Subnet {
    int ip[4];
    int mask[4];
    int wildcard[4];
    int network[4];
    int broadcast[4];
    int firstHost[4];
    int lastHost[4];

    int cidr;
    int hostsBits;

    uint64_t totalAddresses;
    uint64_t usableHosts;
};

bool ipv4Parser(Subnet& sub) {
    string ip;
    string temp;
    int index = 0;
    string octets[4];

    int limit;

    cout << "Enter IP Address: ";
    getline(cin >> ws, ip);

    for (int i = 0; i < ip.length(); i++) {
        if (isdigit(ip[i])) {
            temp += ip[i];
        }
        else if (ip[i] == '.') {
            if (index < 4) {
                octets[index] = temp;
                index++;
                temp.clear();
            } 
        }
        else {
            cout << "[!] Invalid IP Address!\n";
            return false;
        }
    }


    if (index != 3) {
        cout << "[!] Invalid IP Address!\n";
        return false;
    }

    octets[3] = temp;



    for (int i = 0; i < 4; i++) {
        if (octets[i].empty()) {
            cout << "[!] Eroare critica: Octetul " << i + 1 << " este gol!\n";
            return false;
        }
        else if (octets[i].length() > 3) {
            cout << "[!] Un octet poate avea maxim 3 cifre (0-255)\n";
            return false;
        }
    }

    for (int i = 0; i < 4; i++) {
        if (octets[i][0] == '0' && octets[i].length() > 1) {
            cout << "[!] Octet Invalid! Octetul nu poate incepe cu 0 si sa aibe mai mult de o cifra!\n";
            return false;
        }
    }
    
    for (int i = 0; i < 4; i++) {
        limit = stoi(octets[i]);
        if (limit > 255) {
            cout << "[!] Octet Invalid! Limita unui octet este de 255\n";
            return false;
        }
    }
    
    for (int i = 0; i < 4; i++) {
        sub.ip[i] = stoi(octets[i]);
    }
    
    return true;
}

bool validateCIDR(Subnet& sub) {
    string input;
    int value;
    
    cout << "Enter CIDR Value (0-32): ";
    getline(cin >> ws, input);

    if (input.empty()) {
        cout << "[!] Introduceti un CIDR Valid!\n";
        return false;
    }
    else if (input.length() > 2) {
        cout << "[!] CIDR ul poate fi de maxim 2 cifre!\n";
         return false;
    }

    for (int i = 0; i < input.length(); i++) {
        if (!isdigit(input[i])) {
            cout << "[!] CIDR ul este format din numere intregi!\n";
            return false;
        }
    }
    
    value = stoi(input);
    
    if (value < 0 || value > 32) {
        cout << "[!] Valoarea CIDR ului nu poate fi sub 0 sau mai mare de 32!\n";
        return false;

    }

    sub.cidr = value;
    
    return true;
}

void generateMask(Subnet& sub) {
    int complete;
    int remaining;

    complete = sub.cidr / 8;
    remaining = sub.cidr % 8;

    for (int i = 0; i < complete; i++) {
        sub.mask[i] = 255;
    }

    if (remaining > 0) {
        int exp = 8 - remaining;
        int calcul = pow (2, exp);
        sub.mask[complete] = 256 - calcul;
    }


    if (remaining == 0 ) {
        for (int i = complete; i < 4; i++) {
            sub.mask[i] = 0;
        }
    }
    else if (remaining > 0) {
        for (int i = complete + 1; i < 4; i++) {
            sub.mask[i] = 0;
        }
    }
}

void calculateNetwork(Subnet& sub) {
    for (int i = 0; i < 4; i++) {
        sub.network[i] = sub.ip[i] & sub.mask[i];
    }
}

void generateWildcard(Subnet& sub) {
    for (int i = 0; i < 4; i++) {
        sub.wildcard[i] = (~sub.mask[i]) & 255;
    }
}

void calculateBroadcast(Subnet& sub) {
    for (int i = 0; i < 4; i++) {
        sub.broadcast[i] = sub.network[i] | sub.wildcard[i];
    }
}

void calculateHosts(Subnet& sub) {
    sub.hostsBits = 32 - sub.cidr;

    sub.totalAddresses = 1ULL << sub.hostsBits;

    if (sub.cidr >= 0 && sub.cidr <= 30) {
        sub.usableHosts = sub.totalAddresses - 2;
    }
    else if (sub.cidr == 31) {
        sub.usableHosts = 2;
    }
    else {
        sub.usableHosts = 1;
    }
}

void firstHost(Subnet& sub) {
    for (int i = 0; i < 4; i++) {
        sub.firstHost[i] = sub.network[i];
    }

    if (sub.cidr >= 0 && sub.cidr <= 30) {
        sub.firstHost[3]++;
    }
}

void lastHost(Subnet& sub) {
    for (int i = 0; i < 4; i++) {
        sub.lastHost[i] = sub.broadcast[i];
    }
    if (sub.cidr >= 0 && sub.cidr <= 30) {
        sub.lastHost[3]--;
    }
}

void printAddress(const int address[]) {
    for (int i = 0; i < 4; i++) {
        cout << address[i];
        if (i < 3) {
            cout << ".";
        }
    }
}

void displayResults(Subnet& sub) {
    cout << "\n";
    
    cout << "IPv4 Address: ";
    printAddress(sub.ip);
    cout << "\n";

    cout << "CIDR Prefix: " << "/" << sub.cidr << "\n";

    cout << "Subnet Mask: ";
    printAddress(sub.mask);
    cout << "\n";
    
    cout << "Wildcard Mask: ";
    printAddress(sub.wildcard);
    cout << "\n";

    cout << "Network Address: ";
    printAddress(sub.network);
    cout << "\n";

    cout << "Broadcast Address: ";
    printAddress(sub.broadcast);
    cout << "\n";

    cout << "First Host: ";
    printAddress(sub.firstHost);
    cout << "\n";

    cout << "Last Host: ";
    printAddress(sub.lastHost);
    cout << "\n";

    cout << "Host bits: " << sub.hostsBits;
    cout << "\n";

    cout << "Total Addresses: " << sub.totalAddresses;
    cout << "\n";

    cout << "Usable Hosts: " << sub.usableHosts;
    cout << "\n";
}

void menu(Subnet& sub) {
    cout << "== CTPT01 IPv4 Subnet Calculator ==\n";

    if (!ipv4Parser(sub)) {
        return;
    }

    if (!validateCIDR(sub)) {
        return;
    }

    generateMask(sub);
    calculateNetwork(sub);
    generateWildcard(sub);
    calculateBroadcast(sub);
    calculateHosts(sub);
    firstHost(sub);
    lastHost(sub);

    displayResults(sub);

    cout << "======================";
}

int main() {
    Subnet sub{};

    cout << R"(
          .-=+*#%%####@%##*+-.
        .+#@@@@@@@@.  .@*-@@@@@#:
        +@@@@@@@@@@:   %#.@@@@@@*
        *@@@@@@@@@@:   #%.%@@@@@#
        *@@@@@@@@@@:   *@.#@@@@@@.
        *@@@@@@@@@@-   +@.*@@@@@@:                       ___                 ___
        *@@@@@@@@@@-   =@:=@@@@@@=                      (   )               (   )
        *@@@@@@@@@@-   :@-:@@@@@@*              .--.     | |_        .-..    | |_        .-.    .--.
        +@@@@@@@@@@+.::-@*-@@@@@@%             /    \   (   __)     /    \  (   __)    /    \  (_  |
        =@@@@@@@@@@@@@@@@@@@@@@@@@+=-.        |  .-. ;   | |       ' .-,  ;  | |      |  .-. ;   | |
        =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#:      |  |(___)  | | ___   | |  . |  | | ___  |  | | |   | |
     -*%@@@@@@@@@@@@%*+=------=+*#%@@@@@      |  |       | |(   )  | |  | |  | |(   ) |  | | |   | |
   .*@@@@@@@@@@@@@*:..-=:.       .*@@@#-      |  | ___   | | | |   | |  | |  | | | |  |  | | |   | |
   :@@@@@@@@#%@@@* .++%@@@%%#= :#@%+-.        |  '(   )  | ' | |   | |  ' |  | ' | |  |  ' | |   | |
    -#@@@@@+ .+*=  =+#@@@@@@%  =@@+           '  `-' |   ' `-' ;   | `-'  '  ' `-' ;  '  `-' /   | |
      :=*%@%-.     *#+@@@@@@+   *@@:           `.__,'     `.__.    | \__.'    `.__.    `.__,'   (___)
          -%@#+.   *+ :=+*+:     %@:                               | |
           -@#.    #=        ::::#+                               (___)
           .@@#:   %: ::::-=#@@%%@#=--.           ____   _   _   ____   _   _   _____   _____
           :@@%*+::#  :=+*##*=::#*==-:           / ___| | | | | | __ ) | \ | | | ____| |_   _|
           #@@@=:=%#:          :%                \___ \ | | | | |  _ \ |  \| | |  _|     | |
          *@@@@@=:#=*#*=:.     -*                 ___) || |_| | | |_) || |\  | | |___    | |
       .=%@@@@@@@@*  .=*%%##*##%-                |____/  \___/  |____/ |_| \_| |_____|   |_|
 .-=+#%@@@@@@@@@@@@@*-   .::-+*:#
-*%@@@@@@@@@@@@@@@@@@@@#=.      %+.
   :=*%@@@@@@@@@@@@@@@@@@@#=.  .@@%*=.
      .-*@@@@@@@@@@%#***#%@@%+. #@@@@@+
         :+@@@@@%*++*#%@@@@@@@%-.%@@*:
           .+@@%##@@@@@@@@@@@@@@+-%-
             :#@@@@@@@@@@@@@@@@@@=.
    )";

    menu(sub);
}