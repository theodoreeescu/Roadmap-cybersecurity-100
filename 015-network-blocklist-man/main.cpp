#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <fstream>
#include <filesystem>
namespace fs = std::filesystem;


struct BlockedHost {
    std::string ip;
    std::string reason;
};

bool isBlank(const std::string& value) {
    for (std::size_t i{0}; i < value.length(); i++) {
        if (!std::isspace(static_cast<unsigned char>(value[i]))) {
            return false;
        }
    }
    return true;
}

std::string Directory() {
    std::string directory;
    std::error_code ec;
    
    while (true) {
        std::cout << "[!] Enter filepath: ";
        if (!getline(std::cin >> std::ws, directory)) {
            std::cout << "[!] Input error stream!\n";
            return "0";
        }

        if (directory == "0") {
            return "0";
        }
        if (!fs::exists(directory, ec)) {
            if (ec) {
                std::cout << "[!] Filesystem error: " << ec.message() << "\n";
                    continue;
            }
            std::cout << "[!] File does not exist!\n";
                continue;
        }
        else if (!fs::is_regular_file(directory, ec)) {
            if (ec) {
                std::cout << "[!] Filesystem error: " << ec.message() << "\n";
                continue;
            }
            std::cout << "[!] The directory specified is not a regular file!\n";
            continue;
        }
        break;
    }
    return directory;
}

bool ipv4Parser(std::string& ip) {
    std::string octets[4];
    int dots = 0;
    int index = 0;
    std::string temp;

    for (int i{0}; i < ip.length(); i++) {
        if (std::isdigit(static_cast<unsigned char>(ip[i]))) {
            temp += ip[i];
        }
        else if (ip[i] == '.') {
            if (index < 4 && dots < 3) {
                octets[index] = temp;
                index++;
                temp.clear();
                dots++;
            }
            else {
                return false;
            }
        }
        else {
            std::cout << "[!] Invalid IP!\n";
            return false;
        }
    }
    if (dots != 3) {
        std::cout << "[!] Invalid IP!\n";
        return false;
    }

    octets[index] = temp;

    for (int i = 0; i < 4; i++) {
        if (octets[i].empty()) {
            std::cout << "[!] IP Can't have empty bytes!\n";
            return false;
        }
        else if (octets[i].length() > 3) {
            std::cout << "[!] Invalid IP!\n";
            return false;
        }
        else if (octets[i].length() > 1 && octets[i][0] == '0') {
            std::cout << "[!] Bytes can't start with 0 and have more than 1 character!\n";
            return false;
        }
        int value = std::stoi(octets[i]);
        if (value > 255) {
            std::cout << "[!] An IP byte can't be bigger than 255!\n";
            return false;
        }
     }
     return true;
}

void loadBlocklist( std::vector<BlockedHost>& blocklist, const std::string& filepath) {
    BlockedHost host;
    std::ifstream blist(filepath);
    std::string line;
    int success = 0;
    int invalid = 0;
    int ignored = 0;
    
    if (!fs::exists(filepath)) {
        std::cout << "[!] Blocked list file doesn't exist!\n";
        return;
    }

    if (!blist.is_open()) {
        std::cout << "[!] File couldn't open!\n";
        return;
    }

    while (getline(blist, line)) {
        if (isBlank(line)) {
            ignored++;
            continue;
        }

        size_t pos = line.find('|');

        if (pos == std::string::npos) {
            std::cout << "[!] Delimiter coulnd't be found in line!\n";
            invalid++;
            continue;
        }
        std::string ip = line.substr(0, pos);
        std::string reason = line.substr(pos + 1);
        if (isBlank(reason)) {
            std::cout << "[!] Empty reason\n";
            invalid++;
            continue;
        }

        if (!ipv4Parser(ip)) {
            invalid++;
            continue;
        }

        bool duplicate = false;

        size_t spos = line.find('|', pos + 1);
        if (spos != std::string::npos) {
            std::cout << "[!] Multiple delimiters detected!\n";
            invalid++;
            continue;
        }

        for (size_t i{0}; i < blocklist.size(); i++) {
            if (blocklist[i].ip == ip) {
                duplicate = true;
                invalid++;
                break;
            }
        }
        if (duplicate) {
            continue;
        }

        host.ip = ip;
        host.reason = reason;
        blocklist.push_back(host);
        success++;
    }

    int total = success + invalid;

    if (blist.bad()) {
        std::cout << "[!] An critical stream error occurred!\n";
        return;
    }

    if (blist.fail() && !blist.eof()) {
        std::cout << "[!] An error occurred!\n";
        return;
    }
    
    std::cout << "\n";
    std::cout << "Skipped: " << invalid << "\n";
    std::cout << "Loaded: " << success << "\n";
    std::cout << "Ignored: " << ignored << "\n";
    std::cout << "Processed: " << total << "\n";
    std::cout << "==========================\n";
    std::cout << "[+] Blocklist loaded successfully\n";
    std::cout << "\n";
}

void showBlocklist(const std::vector<BlockedHost>& blocklist) {
    int index = 1;
    if (blocklist.empty()) {
        std::cout << "[!] The blocklist is empty\n";
        return;
    }

    for (const BlockedHost& host : blocklist) {
        std::cout << "[" << index << "]" << "\n";
        std::cout << "IP: " << host.ip << "\n";
        std::cout << "Reason: " << host.reason << "\n";
        std::cout << "\n";
        index++;
    }
}

void saveBlocklist(const std::vector<BlockedHost>& blocklist, const std::string& filepath = "E:/Projects/015-network-blocklist-man/blocklist.txt") {
    while (true) {
        if (blocklist.empty()) {
            std::cout << "[!] The blocklist is empty!\n";
            std::cout << "[!] Saving will remove all entries from the file.\n";
        }

        std::string choice;
        std::cout << "[?] Are you sure you want to overwrite your config file?\n";
        std::cout << "[!] It will erase all your current data in config file.\n";
        std::cout << "(Y/N)\n";

        if (!getline(std::cin, choice)) {
            std::cout << "[!] Input error!\n";
            return;
        }

        if (choice.empty()) {
            std::cout << "[!] Invalid input\n";
            return;
        }

        if (choice == "Y" || choice == "y") {
            break;
        }
        else if (choice == "N" || choice == "n") {
            return;
        }
        else {
            std::cout << "[!] Invalid choice!\n";
        }
    }
    
    std::ofstream blist(filepath, std::ios::trunc);

    if (!blist.is_open()) {
        std::cout << "[!] An error occurred while opening the file!\n";
        return;
    }

    for (const BlockedHost& host : blocklist) {
        blist << host.ip << "|" << host.reason << "\n";
    }

    if (blist.bad()) {
        std::cout << "[!] An I/O error occurred!\n";
        return;
    }

    if (blist.fail()) {
        std::cout << "[!] A stream error occurred!\n";
        return;
    }
    
    blist.close();


    if (blist.fail()) {
        std::cout << "[!] Failed to close the file\n";
        return;
    }

    std::cout << "[+] The file has been saved successfully!\n";
    std::cout << "[+] The file has been closed!\n";
}

void addIp(std::vector<BlockedHost>& blocklist) {
    BlockedHost host;
    std::string ip;
    std::string reason;
    
    while (true) {
        std::cout << "Enter IP: "; 
        if (!getline(std::cin, ip)) {
            std::cout << "[!] Input ERROR!\n";
            return;
        }
        
        if (ip.empty() || isBlank(ip)) {
            std::cout << "[!] Invalid IP!\n";
            continue;
        }

        if (ipv4Parser(ip)) {
           break;
        }        

    }

    while (true) {

        std::cout << "Enter Reason: ";
        if(!getline(std::cin, reason)) {
            std::cout << "[!] Input ERROR!\n";
            return;
        }
        
        size_t pos = reason.find('|');

        if(reason.empty() || isBlank(reason)) {
            std::cout << "[!] Invalid Reason!\n";
            continue;
        }

        if (pos != std::string::npos) {
            std::cout << "[!] The character '|' can't be used in reason!\n";
            continue;
        }
        break;
    }

    for (size_t i{0}; i < blocklist.size(); i++) {
        if (blocklist[i].ip == ip) {
            std::cout << "[!] IP is already in blocklist\n";
            return;
        }
    }

    host.ip = ip;
    host.reason = reason;
    blocklist.push_back(host);
    std::cout << "[+] IP Added successfully!\n";
}

void removeIp(std::vector<BlockedHost>& blocklist) {
    BlockedHost host;
    std::string ip;
    
    if (blocklist.empty()) {
        std::cout << "[!] The blocklist is empty!\n";
        return;
    }

    while (true) {
        std::cout << "Enter IP: ";
        if (!getline(std::cin, ip)) {
            std::cout << "[!] Input ERROR!\n";
            return;
        }   

        if (ip.empty() || isBlank(ip)) {
            std::cout << "[!] Invalid IP!\n";
            continue;
        }

        if (ipv4Parser(ip)) {
            break;
        }
    }

    bool found = false;

    for (size_t i{0}; i < blocklist.size(); i++) {
        if (ip == blocklist[i].ip) {
            blocklist.erase(blocklist.begin() + i);
            found = true;
            std::cout << "[-] IP Removed successfully!\n";
            break;
        }
        if (ip != blocklist[i].ip) {
            continue;
        }
    }

    if (!found) {
        std::cout << "[!] The IP couldn't be found in the blocklist\n";
        return;
    }
}

void checkIp(const std::vector<BlockedHost>& blocklist) {
    if (blocklist.empty()) {
        std::cout << "[!] The blocklist is empty!\n";
        return;
    }

    std::string ip;

    while (true) {
        std::cout << "Enter IP: ";
        if (!getline(std::cin, ip)) {
            std::cout << "[!] Input ERROR!\n";
            return;
        }

        if (ip.empty()) {
            std::cout << "[!] Invalid IP!\n";
            continue;
        }

        if (ipv4Parser(ip)) {
            break;
        }
    }

    bool found = false;

    for (size_t i{0}; i < blocklist.size(); i++) {
        if (blocklist[i].ip == ip) {
            std::cout << "\n";
            std::cout << "[!] IP Found in blocklist!\n";
            std::cout << "IP: " << blocklist[i].ip << "\n";
            std::cout << "Reason: " << blocklist[i].reason << "\n"; 
            std::cout << "Status: BLOCKLISTED\n";
            found = true;
            break;
        }
        else if (blocklist[i].ip != ip) {
            continue;
        }
    }
    if (!found) {
        std::cout << "[!] IP Not found in blocklist!\n";
        std::cout << "Status: NOT BLOCKLISTED\n";
        return;
    }
}

void menu(std::vector<BlockedHost>& blocklist) {
std::string choice;
    while (true) {
        std::cout << "\n";
        std::cout << "[1] Add IP\n";
        std::cout << "[2] Remove IP\n";
        std::cout << "[3] Search IP\n";
        std::cout << "[4] Show blocklist\n";
        std::cout << "[5] Save blocklist\n";
        std::cout << "[0] Exit\n" << "\n";

        std::cout << "> ";
        if (!getline(std::cin, choice)) {
            std::cout << "[!] Input ERROR!\n";
            return;
        }

        if (choice == "1") {
            addIp(blocklist);
        }
        else if (choice == "2") {
            removeIp(blocklist);
        }
        else if (choice == "3") {
            checkIp(blocklist);
        }
        else if (choice == "4") {
            showBlocklist(blocklist);
        }
        else if (choice == "5") {
            saveBlocklist(blocklist);
        }
        else if (choice == "0") {
            std::cout << "Exiting..\n";
            return;
        }
        else {
            std::cout << "[!] Invalid choice!\n";
            continue;
        }
    } 
}

int main() {
    std::vector<BlockedHost> blocklist;
    std::string filepath = Directory();

    if (filepath == "0") {
        return 0;
    }

    loadBlocklist(blocklist, filepath);

    std::cout << "==================== CTPT01 NETWORK BLOCKLIST MANAGER ====================\n";
    menu(blocklist);

} 
