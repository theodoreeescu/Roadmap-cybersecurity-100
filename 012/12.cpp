#include <iostream>
#include <string>
#include <fstream>
#include <filesystem>

std::string extractSeverity(const std::string& parser) {
    std::string temp;
    bool collecting = false;

    for (int i = 0; i < parser.length(); i++) {
        if (parser[i] == '[') {
            collecting = true;
        }
        
        else if (parser[i] == ']') {
            collecting = false;
            break;
        }

        else if (collecting == true) {
        temp += parser[i];
        }
    }

        if (collecting == true) {
            return "";
        }
    return temp;
}

std::string extractMessage(const std::string& parser) {
    std::string temp;
    bool collecting = false;

    for (int i = 0; i < parser.length(); i++) {
        if (parser[i] == ']' && collecting == false) {
            collecting = true;
            continue;
        }
        
        if(collecting == true && temp.empty() && parser[i] == ' ') {
            continue;
        }

        if (collecting == true) {
            temp += parser[i];
        }
    }

    return temp;
}

bool validateSeverity(const std::string& severity) {
    if (severity == "INFO" || severity == "WARNING" || severity == "ERROR" || severity == "CRITICAL") {
        return true;
    }
    return false;
}

std::string classifyLog(const std::string& severity) {
    if (severity == "INFO") {
        return "LOW";
        }
    else if (severity == "WARNING") {
        return "MEDIUM";
        }
    else if (severity == "ERROR") {
        return "HIGH";
        }
    else if (severity == "CRITICAL") {
        return "URGENT";
        }
    else {
        return "UNKNOWN";
        }   
}

void displayLog(const std::string& parser) {
    std::string severity = extractSeverity(parser);
    std::string message = extractMessage(parser);

    if (validateSeverity(severity) == false) {
        std::cout << "\033[1;91m[!] Invalid log severity!\033[0m\n";
        std::cout << "\n";
        return;
        }
    else {
        std::string priority = classifyLog(severity);
        std::cout << "\33[33m" << "Severity: " << severity << "\033[0m" << "\n";
        std::cout << "\33[35m" << "Message: " << message << "\033[0m" << "\n";
        std::cout << "\33[36m" << "Priority: " << priority << "\033[0m" << "\n";
        std::cout << "\n";
        }
}

struct Logstats {
    int info = 0;
    int warning = 0;
    int error = 0;
    int critical = 0;
    int unknown = 0;
};

void showStatistics(const std::string& filepath) {
    Logstats stats;
    std::ifstream file(filepath);
    std::string line;

    if (!file.is_open()) {
        std::cout << "\033[1;91m[!] File didn't open\033[0m\n";
        std::cout << "\n";
        return;
        }

    while (std::getline(file, line)) {
        std::string severity = extractSeverity(line);

        if (severity == "INFO") {
            stats.info++;
        }
        else if (severity == "WARNING") {
            stats.warning++;
        }
        else if (severity == "ERROR") {
            stats.error++;
        }
        else if (severity == "CRITICAL") {
            stats.critical++;
        }
        else {
            stats.unknown++;
        }
    }

    std::cout << "\033[32m" <<  "INFO: " << stats.info << "\033[0m" << "\n";
    std::cout << "\033[33m" << "WARNING: " << stats.warning << "\033[0m" << "\n";
    std::cout << "\033[31m"<< "ERROR: " << stats.error << "\033[0m" << "\n";
    std::cout << "\033[1;91m" << "CRITICAL: " << stats.critical << "\033[0m" << "\n"; 
    std::cout << "\033[90m" << "UNKNOWN: " << stats.unknown << "\033[0m" << "\n";
    std::cout << "\n";
}

void showAllLogs(const std::string& filepath) {
    std::ifstream file(filepath);
    std::string line;

    if (!file.is_open()) {
        std::cout << "\033[1;91m[!] File didn't open\033[0m\n";
        std::cout << "\n";
        return;
        }


    while(std::getline(file,line)) {
        displayLog(line);
        }
}

void menu(const std::string& filepath) {
    bool running = true;
    std::string choice;

    while (running) {
    std::cout << "[01] Show all logs\n";
    std::cout << "[02] Show statistics\n";
    std::cout << "[00] Exit\n";
    std::cout << "Select option: ";
    std::getline(std::cin >> std::ws, choice);
    std::cout << "\n";

    if (choice == "1" || choice == "01") {
        showAllLogs(filepath);
        }
    else if (choice == "2" || choice == "02") {
        showStatistics(filepath);
        }
    else if (choice == "0" || choice == "00") {
        std::cout << "\033[31mExiting...\033[0m\n";
        running = false;
        }
    else {
        std::cout << "\033[1;91m[!] Invalid choice!\033[0m\n";
        }
    }
}

int main() {
    std::cout << "\033[35m|| CTPT01 :: LOG ANALYZER v1.1 ||\033[0m\n";
    std::cout << "\033[35m[+] System initialized successfully.\033[0m\n";
    std::string filepath;

    std::cout << "Enter log file path: ";
    std::getline(std::cin, filepath);

    if (filepath.empty()) {
        std::cout << "\033[1;91m[!] Invalid file path!\033[0m\n";
        return 1;
        }   
    else if (!std::filesystem::exists(filepath)) {
        std::cout << "\033[1;91m[!] Critical error! File path doesn't exist\033[0m\n";
        return 1;
        }
    else if (!std::filesystem::is_regular_file(filepath)) {
        std::cout << "\033[1;91m[!] Path is not a regular file!\033[0m\n";
        return 1;
    }

    menu(filepath);
}