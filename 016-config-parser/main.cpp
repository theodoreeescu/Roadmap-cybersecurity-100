#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <cctype>
namespace fs = std::filesystem;

struct conf {
    std::string key;
    std::string value;
};

bool isBlank(const std::string& value) {
   for (size_t i{0}; i < value.length(); i++) {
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

std::string trim(const std::string& text) {
    size_t start = text.find_first_not_of(" \t\r\n");
    size_t end = text.find_last_not_of(" \t\r\n");

    if (start == std::string::npos || end == std::string::npos) {
        return "";
    }


    std::string result = text.substr(start, end - start + 1);
    return result;
}

bool loadConf(std::vector<conf>& settings, const std::string& filepath) {
    conf entry;
    std::string line;
    std::ifstream cfg(filepath);

    if (!cfg.is_open()) {
        std::cout << "[!] File couldn't open!\n";
        return false;
    }

    settings.clear();

    int invalid = 0;
    int success = 0;
    int ignored = 0;
    int duplicates = 0;

    while(getline(cfg, line)) {
        bool duplicate = false;
        if (line.empty() || isBlank(line)) {
            std::cout << "[!] Line empty!\n";
            ignored++;
            continue;
        }

        std::string ltrim = trim(line);
        if (ltrim[0] == '#') {
            ignored++;
            continue;
        }

        size_t pos = ltrim.find('=');
        if (pos == std::string::npos) {
            std::cout << "[!] Delimiter not found!\n";
            invalid++;
            continue;
        }

        std::string key = ltrim.substr(0, pos);
        key = trim(key);
        std::string value = ltrim.substr(pos + 1); // ' value'
        value = trim(value);

        if (key.empty() || isBlank(key)) {
            std::cout << "[!] Empty key\n";
            invalid++;
            continue;
        }

        if (value.empty() || isBlank(value)) {
            std::cout << "[!] Empty value!\n";
            invalid++;
            continue;
        }

        for (size_t i{0}; i < settings.size(); i++) {
            if (settings[i].key == key) {
                duplicates++;
                duplicate = true;
                break;
            }
        }
        
        if (duplicate) {
            continue;
        }

        entry.key = key;
        entry.value = value;
        settings.push_back(entry);
        success++;
    }

    if (cfg.bad()) {
        std::cout << "[!] An critical stream error occurred!\n";
        return false;
    }

    if (cfg.fail() && !cfg.eof()) {
        std::cout << "[!] An error occurred!\n";
        return false;
    }


    int total = success + invalid + duplicates + ignored;

    std::cout << "Loaded: " << success << "\n";
    std::cout << "Skipped: " << invalid << "\n";
    std::cout << "Ignored: " << ignored << "\n";
    std::cout << "Duplicates: " << duplicates << "\n";
    std::cout << "Total: " << total << "\n";
    std::cout << "==========================\n";
    std::cout << "[!] Config file loaded successfully!\n";
    std::cout << "\n";
    return true;
}

void displayConf(const std::vector<conf>& settings) {
    std::cout << "============== CONFIGURATION ==============\n";
    for (size_t i{0}; i < settings.size(); i++) {
        std::cout << settings[i].key << " : " << settings[i].value << "\n";
    }
    std::cout << "==========================================\n";
    std::cout << "Total settings: " << settings.size() << "\n";
    std::cout << "\n";
}

void searchConf(const std::vector<conf>& settings) {
    std::string search;
    bool found = false;

    if (settings.empty()) {
        std::cout << "[!] Config file is empty!\n";
        return;
    }

    while (true) {
        std::cout << "Enter key: ";
        if (!getline(std::cin, search)) {
            std::cout << "[!] Input stream error!\n";
            return;
        }


        if (isBlank(search)) {
            std::cout << "[!] Invalid key!\n";
            continue;
        }
        break;
    }

    search = trim(search);
    for (size_t i{0}; i < settings.size(); i++) {
        if (settings[i].key == search) {
            std::cout << "[+] Value: " << settings[i].value << "\n";
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << "[!] Key not found!\n";
    }

}

void menu(std::vector<conf>& settings, const std::string& filepath) {
    std::string choice;
    while (true) {
        std::cout << "\n";
        std::cout << "==============================\n";
        std::cout << "CTPT 01 Config Parser\n";
        std::cout << "==============================\n";
        std::cout << "[1] Reload config\n";
        std::cout << "[2] Display settings\n";
        std::cout << "[3] Search settings\n";
        std::cout << "[0] Exit\n";
        std::cout << "==============================\n";
        std::cout << "\n";

        std::cout << "> ";
        if (!getline(std::cin, choice)) {
            std::cout << "[!] Input stream error!\n";
            return;
        }

        if (choice.empty() && isBlank(choice)) {
            std::cout << "[!] Invalid choice!\n";
            continue;
        }

        if (choice == "1") {
            loadConf(settings, filepath);
        }
        else if (choice == "2") {
            displayConf(settings);
        }
        else if (choice == "3") {
            searchConf(settings);
        }
        else if (choice == "0") {
            std::cout << "[!] Exiting..\n";
            return;
        }
        else {
            std::cout << "[!] Invalid choice!\n";
            continue;
        }
    }
}

int main() {
    std::vector<conf> settings;

    std::string filepath = Directory();

    if (filepath == "0") {
        return 0;
    }

    if (!loadConf(settings, filepath)) {
        std::cout << "[!] Loading config file failed!\n";
        return 0;
    }
    
    menu(settings, filepath);
}