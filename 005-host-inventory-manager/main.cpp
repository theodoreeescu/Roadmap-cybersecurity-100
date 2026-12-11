#include <iostream>
#include <cctype>
#include <string>
#include <iomanip>
using namespace std;

struct Host {
    string hostname;
    string ip;
    string os;
    string gateway;
    bool online = false;
};

void addHost(Host hosts[], int &count) {
    string status;

    if (count < 30) {
        cout << "\nHostname: ";
        getline(cin >> ws, hosts[count].hostname);
        cout << "\n";

        cout << "IP: ";
        cin >> hosts[count].ip;
        cout << "\n";

        cout << "OS: ";
        getline(cin >> ws, hosts[count].os);
        cout << "\n";

        cout << "Gateway: ";
        cin >> hosts[count].gateway;
        cout << "\n";



        while (true)
        {
            cout << "Status (online / offline): ";
            cin >> status;
            for (int i = 0; i < status.length(); i++)
            {
                status[i] = tolower(static_cast<unsigned char>(status[i]));
            }
            if (status == "online" || status == "1")
            {
                hosts[count].online = true;
                break;
            }
            else if (status == "offline" || status == "0")
            {
                hosts[count].online = false;
                break;
            }
            else
            {
                cout << "\n[!] Invalid input!\n";
            }
            cout << "\n";
        }
        count++;
        cout << "\n[+] Host added successfully!\n";
        cout << "[!] Inventory capacity: " << count << "/" << "30" << "\n";
    }
    else {
        cout << "\n[!] Inventory is full!" << "\n";
    }
}

void listHost(const Host hosts[], int count) {
        if (count == 0) {
        cout << "\n[!] Inventory is empty!\n";
    }


 for (int i = 0; i < count; i++) {
        cout << "\n";
        cout << "Host Name: " << hosts[i].hostname << "\n";
        cout << "Host IP: " << hosts[i].ip << "\n";
        cout << "Host OS: " << hosts[i].os << "\n";
        cout << "Host Gateway: " << hosts[i].gateway << "\n";
        cout << "Online: "<< boolalpha << hosts[i].online << "\n";
        cout << "\n";
    }

}

void removeHost(Host hosts[], int& count) {
    string input;
    int choice;
    int index;

    // verifica daca inv e gol
    if (count == 0) {
        cout << "\n[!] Inventory is empty!\n";
        return;
    }


    // lista cu hosturi
    cout << "\n[+] Select host to remove\n\n";
    for (int i = 0; i < count; i++) {
        cout << "[" << i + 1 << "]" << " " << hosts[i].hostname << "\n";
    }

    // introducem input , si verificam daca e corect input ul 
    while (true) {
        cout << "\nEnter host ID: ";
        bool valid = true;
        if (!getline(cin >> ws, input)) {
            cout << "\n[!] Input stream failure!\n";  // probabil va intrebati de unde stiam eu de input stream failure
            return;                               // am descoperit din greseala, m am documentat si am rezolvat! 
        }
        for (int i = 0; i < input.length(); i++) {
            if (!isdigit(input[i])) {
                valid = false;
            }
        }
        if (valid == false) {
            cout << "\n[!] Invalid input!\n";
            continue;
        }
        if (input.length() > 2 || input.empty()) {
            cout << "\n[!] Max ID number is 30!\n";
            continue;
        }


        choice = stoi(input);

        if (choice >= 1 && choice <= count) {
            break;
        }
        else {
            cout << "\n[!] Invalid ID!\n";
        }
}

    index = choice - 1;

    for (int i = index; i < count - 1; i++) {
        hosts[i] = hosts[i + 1];
    }
    count--;
    cout << "\n[-] Host removed!\n";
    cout << "[!] Remaining hosts: " << count << "\n";
}

void searchHost(Host hosts[], int count) {
    string choice;
    string input;

    if (count == 0) {
        cout << "\n[!] Inventory is empty!\n";
        return;
    }

    while (true) {
        bool found = false;
        cout << "\n[1] Search by hostname\n";
        cout << "[2] Search by IP\n";
        cout << "[0] Exit to menu\n";
        cout << "\nEnter Choice: ";
        getline(cin >> ws, choice);
        if (choice == "1") {
            cout << "\nEnter hostname: ";
            getline(cin >> ws, input);
            for (int i = 0; i < count; i++) {
                if (input == hosts[i].hostname) {
                    cout << "\n[+] Host found!\n\n";
                    found = true;
                    cout << "Hostname: " << hosts[i].hostname << "\n";
                    cout << "IP: " << hosts[i].ip << "\n";
                    cout << "OS: " << hosts[i].os << "\n";
                    cout << "Gateway: " <<  hosts[i].gateway << "\n";
                    cout << "Online: " << hosts[i].online << "\n";
                }
            }
            if (found == false) {
                 cout << "\n[!] Host not found!\n";
            }
        }
        else if (choice == "2") {
            cout << "\nEnter IP: ";
            getline(cin >> ws, input);
            for (int i = 0; i < count; i++) {
                if (input == hosts[i].ip) {
                    cout << "\n[+] Host found!\n\n";
                    found = true;
                    cout << "Hostname: " << hosts[i].hostname << "\n";
                    cout << "IP: " << hosts[i].ip << "\n";
                    cout << "OS: " << hosts[i].os << "\n";
                    cout << "Gateway: " <<  hosts[i].gateway << "\n";
                    cout << "Online: " << hosts[i].online << "\n";
                }
            }
            if (found == false) {
                 cout << "\n[!] Host not found!\n";
            }
        }
        else if (choice == "0") {
            cout << "\nExiting..\n";
            return;
        }

    }

}

void menu(Host hosts[], int& count) {
    string choice;
    bool firstrun = true;
    while (true) {
        if (!firstrun) {
            cout << "\n";
        }
        firstrun = false;

        cout << "[1] Add host\n";
        cout << "[2] List hosts\n";
        cout << "[3] Remove hosts\n";
        cout << "[4] Search hosts\n";
        cout << "[0] Exit\n";
        cout << "\nEnter choice: ";

        getline(cin >> ws, choice);

        if (choice == "1") {
            addHost(hosts, count);
        }
        else if (choice == "2") {
            listHost(hosts, count);
        }
        else if (choice == "3") {
            removeHost(hosts, count);
        }
        else if (choice == "4") {
            searchHost(hosts, count);
        }
        else if (choice == "0") {
            cout << "\n[+] Exiting..\n";
            return;
        }
        else {
            cout << "\n[!] Invalid choice!\n";
        }
    }   
}

    int main() {
        Host hosts[30];
        int count = 0;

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


    menu(hosts, count);
    }

// Terminat la ora 03:51 AM