#include <iostream>
#include <string>
#include <cctype>
using namespace std;

void lupinparser() {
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
            return;
        }
    }


    if (index != 3) {
        cout << "[!] Invalid IP Address!\n";
        return;
    }

    octets[3] = temp;



    for (int i = 0; i < 4; i++) {
        if (octets[i].empty()) {
            cout << "[!] Eroare critica: Octetul " << i + 1 << " este gol!\n";
            return;
        }
        else if (octets[i].length() > 3) {
            cout << "[!] Un octet poate avea maxim 3 cifre (0-255)\n";
            return;
        }
    }

    for (int i = 0; i < 4; i++) {
        if (octets[i][0] == '0' && octets[i].length() > 1) {
            cout << "[!] Octet Invalid! Octetul nu poate incepe cu 0 si sa aibe mai mult de o cifra!";
            return;
        }
    }
    
    for (int i = 0; i < 4; i++) {
        limit = stoi(octets[i]);
        if (limit > 255) {
            cout << "[!] Octet Invalid! Limita unui octet este de 255\n";
            return;
        }
    }
    
    
    cout << "Octet 1: " << octets[0] << "\n";
    cout << "Octet 2: " << octets[1] << "\n";
    cout << "Octet 3: " << octets[2] << "\n";
    cout << "Octet 4: " << octets[3] << "\n";
}


int main() {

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
        =@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#:      |  |(___)  | | ___   | |  . |  | | ___  | |  | |   | |
     -*%@@@@@@@@@@@@%*+=------=+*#%@@@@@      |  |       | |(   )  | |  | |  | |(   ) | |  | |   | |
   .*@@@@@@@@@@@@@*:..-=:.       .*@@@#-      |  | ___   | | | |   | |  | |  | | | |  | |  | |   | |
   :@@@@@@@@#%@@@* .++%@@@%%#= :#@%+-.        |  '(   )  | ' | |   | |  ' |  | ' | |  | '  | |   | |
    -#@@@@@+ .+*=  =+#@@@@@@%  =@@+           '  `-' |   ' `-' ;   | `-'  '  ' `-' ;  '  `-' /   | |
      :=*%@%-.     *#+@@@@@@+   *@@:           `.__,'     `.__.    | \__.'    `.__.    `.__,'   (___)
          -%@#+.   *+ :=+*+:     %@:                               | |
           -@#.    #=        ::::#+                               (___)
           .@@#:   %: ::::-=#@@%%@#=--.
           :@@%*+::#  :=+*##*=::#*==-:
           #@@@=:=%#:          :%
          *@@@@@=:#=*#*=:.     -*
       .=%@@@@@@@@*  .=*%%##*##%-
 .-=+#%@@@@@@@@@@@@@*-   .::-+*:#
-*%@@@@@@@@@@@@@@@@@@@@#=.      %+.
   :=*%@@@@@@@@@@@@@@@@@@@#=.  .@@%*=.
      .-*@@@@@@@@@@%#***#%@@%+. #@@@@@+
         :+@@@@@%*++*#%@@@@@@@%-.%@@*:
           .+@@%##@@@@@@@@@@@@@@+-%-
             :#@@@@@@@@@@@@@@@@@@=.

)" << endl;

    lupinparser();
}