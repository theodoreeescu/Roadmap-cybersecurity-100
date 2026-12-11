#include <iostream>
#include <string>
#include <filesystem>
#include <fstream>
#include <cctype>
#include <system_error>
namespace fs = std::filesystem;

// The hosts struct
struct Host {
    std::string ip;
    int failed = 0;
    int success = 0;
};


// These colors are optional , but for good CLI UI is ok to keep them
namespace color {
    constexpr const char* RED     = "\033[31m";
    constexpr const char* GREEN   = "\033[32m";
    constexpr const char* YELLOW  = "\033[33m";
    constexpr const char* BLUE    = "\033[34m";
    constexpr const char* MAGENTA = "\033[35m";
    constexpr const char* CYAN    = "\033[36m";
    constexpr const char* WHITE   = "\033[37m";
    constexpr const char* GRAY    = "\033[90m";
    constexpr const char* RESET   = "\033[0m";
    constexpr const char* BOLD    = "\033[1m";
    constexpr const char* BOLD_RED     = "\033[1;31m";
}

Host hosts[100];

std::string Directory(std::string directory) {
    std::error_code ec;
    std::cout << "Enter log filepath: ";
    std::getline(std::cin >> std::ws, directory);
    if (!fs::exists(directory, ec)) {
        if (ec) {
            std::cout << color::BOLD_RED << "[!] Filesystem error: " << ec.message() << color::RESET << "\n";
            return "";
        }
        std::cout << color::BOLD_RED << "[!] Directory don't exist!\n" << color::RESET;
        return "";
    }
    else if (!fs::is_regular_file(directory, ec)) {
        std::cout << color::BOLD_RED << "[!] The directory specified is not a regular file!\n" << color::RESET;
        return "";
    }
    return directory;
}

bool ipv4Parser(const std::string& ip) {
    std::string octets[4];
    int dots = 0;
    int index = 0;
    std::string temp;

    for (int i = 0; i < ip.length(); i++) {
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
                std::cout << color::BOLD_RED << "[!] Invalid IP!\n" << color::RESET;
                return false;
            }
        }
        else {
            std::cout << color::BOLD_RED << "[!] Invalid IP!\n" << color::RESET;
            return false;
        }
    }
    if (dots != 3) {
        std::cout << color::BOLD_RED << "[!] Invalid IP!\n" << color::RESET;
        return false;
    }

    octets[index] = temp;

    for (int i = 0; i < 4; i++) {
        if (octets[i].empty()) {
            std::cout << color::BOLD_RED << "[!] IP Can't have empty bytes!\n" << color::RESET;
            return false;
        }
        else if (octets[i].length() > 3) {
            std::cout << color::BOLD_RED << "[!] Invalid IP!\n" << color::RESET;
            return false;
        }
        else if (octets[i].length() > 1 && octets[i][0] == '0') {
            std::cout << color::BOLD_RED << "[!] Bytes can't start with 0 and have more than 1 character!\n" << color::RESET;
            return false;
        }
        int value = std::stoi(octets[i]);
        if (value > 255) {
            std::cout << color::BOLD_RED << "[!] An IP byte can't be bigger than 255!\n" << color::RESET;
            return false;
        }
     }

     return true;
}

int searchIP(const std::string& ip, int count) {
    for (int i = 0; i < count; i++) {
        if (hosts[i].ip == ip) {
            return i;
        }
    }
    return -1;
}

void countEvent(const std::string& status, int index) {
    if (status == "FAILED") {
        hosts[index].failed++;
    }
    else if (status == "SUCCESS") {
        hosts[index].success++;
    }
}

void detectThreats(int count, int threshold) {
    for (int i = 0; i < count; i++) {
        if (hosts[i].failed >= threshold) {
            std::cout << color::BOLD_RED << "[SECURITY ALERT]\n" << color::RESET;
            std::cout << color::BOLD_RED << "Source IP: " << color::RESET << hosts[i].ip << "\n";
            std::cout << color::BOLD_RED << "Failed attempts: " << color::RESET << hosts[i].failed << "\n";
            std::cout << color::RED << "Threat: Potential Brute force\n" << color::RESET;
        }
    }
}

void report(int count, int threshold, int invalidEntries, int droppedEvents) {
    int totalFailed = 0;
    int totalSuccess = 0;
    int suspiciousIPs = 0;

    for (int i = 0; i < count; i++) {
        totalFailed += hosts[i].failed;
        totalSuccess += hosts[i].success;
        if (hosts[i].failed >= threshold) {
            suspiciousIPs++;
        }
    }
    int totalEvents = totalFailed + totalSuccess;

    std::cout << "============= SCAN REPORT =============\n";
    std::cout << "Total events: " << totalEvents << "\n";
    std::cout << color::GREEN << "Successful logins: " << totalSuccess << color::RESET << "\n";
    std::cout << color::BOLD_RED << "Failed logins: " << totalFailed << color::RESET << "\n";
    std::cout << "Unique IP addresses: " << count << "\n";
    std::cout << color::RED << "Suspicious IPs: " << suspiciousIPs << color::RESET << "\n";
    std::cout << color::GRAY << "Invalid Entries: " << invalidEntries << color::RESET << "\n";
    std::cout << "\n";
    std::cout << color::BOLD_RED << "Dropped events: " << droppedEvents << color::RESET << "\n";
    std::cout << "=======================================\n";
}

void parser() { 
    std::string directory;
    directory = Directory(directory);
    
    if (directory.empty()) {
        std::cout << color::BOLD_RED << "[!] Invalid Directory!\n" << color::RESET;
        return;
    }

    std::string line;
    std::ifstream file(directory);
    
    if (!file.is_open()) {
        std::cout << color::BOLD_RED << "[!] File cannot open!\n" << color::RESET;
        return;
    }

    int count = 0;
    int invalidEntries = 0;
    int droppedEvents = 0;
    int threshold;

    std::cout << "Enter detection threshold: ";
    std:: cin >> threshold;
    
    if (std::cin.fail()) {
        std::cout << color::BOLD_RED << "[!] Threshold can't be read!\n" << color::RESET;
        return;
    }
    
    if (threshold <= 0) {
        std::cout << color::BOLD_RED << "[!] Invalid threshold!\n" << color::RESET;
        return;
    }


    while (std::getline(file, line)) {
        int openingBrackets = 0;
        int closingBrackets = 0;
        bool collecting = false;
        bool closed = false;
        bool separator = false;

        std::string status;
        std::string ip;

        if (line.empty()) {
            invalidEntries++;
            continue;
            }
        else if (line[0] != '[') {
            invalidEntries++;
            continue;
            }
        
        for (int i = 0; i < line.length(); i++) {
            if (line[i] == '[') {
                collecting = true;
                openingBrackets++;
            }
            else if (line[i] == ']') {
                collecting = false;
                closed = true;
                closingBrackets++;
                if (i + 1 < line.length() && line[i + 1] == ' ') {
                    separator = true;
                }
            }
            else if (collecting) {
                status += line[i];
            }
            else if (closed && ip.empty() && line[i] == ' ') {
                continue;
            }
            else if (closed) {
                ip += line[i];
            }
        }
        if (openingBrackets != 1 || closingBrackets != 1) {
            invalidEntries++;
            continue;
        }

        if (status != "FAILED" && status != "SUCCESS") {
            invalidEntries++;
            continue;
        }

        if (ip.empty()) {
            invalidEntries++;
            continue;
        }

        if (!separator) {
            invalidEntries++;
            continue;
        }
        
        if (!ipv4Parser(ip)) {
            invalidEntries++;
            continue;
        }
        int index = searchIP(ip, count);

        if (index == -1 && count < 100) {
            hosts[count].ip = ip;
            index = count;
            count++;
        }

        if (index == -1) {
            std::cout << color::RED << "[!] Host capacity reached!\n" << color::RESET;
            droppedEvents++;
            continue;
        }

        countEvent(status, index);
    }
    if (file.bad()) {
        std::cout << color::BOLD_RED << "[!] CRITICAL ERROR: I/O Error!\n" << color::RESET;
        return;
    }

    detectThreats(count, threshold);
    report(count, threshold, invalidEntries, droppedEvents);
}

int main() {
    std::cout << "CTPT01 Brute Force Detector v1.0\n";
    parser();
}
