#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <cctype>
#include <system_error>
namespace fs = std::filesystem;

// colors no? why to not use them =))))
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

struct Asset {
    std::string hostname;
    std::string ip;
    std::string os;
    std::string type;
    std::string status;
};

struct ImportStats {
    int processed = 0;
    int imported = 0;
    int updated = 0;
    int duplicates = 0;
    int conflicts = 0;
    int invalid = 0;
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
    std::cout << "[!] Enter CSV filepath: ";
    std::getline(std::cin >> std::ws, directory);
    if (directory == "0") {
        return "0";
    }
    if (!fs::exists(directory, ec)) {
        if (ec) {
            std::cout << color::BOLD_RED << "[!] Filesystem error: " << ec.message() << "\n" << color::RESET;
            return "";
        }
        std::cout << color::BOLD_RED << "[!] File does not exist!\n" << color::RESET;
        return "";
    }
    else if (!fs::is_regular_file(directory, ec)) {
        if (ec) {
            std::cout << color::BOLD_RED << "[!] Filesystem error: " << ec.message() << "\n" << color::RESET;
            return "";
        }
        std::cout << color::BOLD_RED << "[!] The directory specified is not a regular file!\n" << color::RESET;
        return "";
    }


    return directory;
}

bool parseAsset(const std::string& line, Asset& asset) {
    
    if (line.empty() || line.back() == ',') {
        return false;
    }


    std::stringstream ss(line);
    std::string field;
    int count = 0;

    while (std::getline(ss, field, ',')) {
        switch (count) {
            case 0:
                asset.hostname = field;
                break;
            
            case 1:
                asset.ip = field;
                break;

            case 2: 
                asset.os = field;
                break;
            
            case 3:
                asset.type = field;
                break;

            case 4: 
                asset.status = field;
                break;
        }
        count++;
    }

    return count == 5;
}   

bool validateIpv4(const std::string& ip) {
    std::string octets[4];
    int dots = 0;
    int index = 0;
    std::string temp;

    for (std::size_t i{0}; i < ip.length(); i++) {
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

    // octets validation

    for (int i{0}; i < 4; i++) {
        if (octets[i].empty()) {
            std::cout << color::BOLD_RED << "[!] Bytes can't be empty!\n" << color::RESET;
            return false;
        }
        else if (octets[i].front() == '0' && octets[i].length() > 1) {
            std::cout << color::BOLD_RED << "[!] Bytes can't start with 0 and have more than 1 character!\n" << color::RESET;
            return false;
        }
        else if (octets[i].length() > 3) {
            std::cout << color::BOLD_RED << "[!] Invalid Byte!\n" << color::RESET;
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

bool validateAsset(const Asset& asset) {
    if (isBlank(asset.hostname) || isBlank(asset.ip) || isBlank(asset.os) || isBlank(asset.type) || isBlank(asset.status)) {
        std::cout << color::BOLD_RED << "[!] Missing mandatory field!\n" << color::RESET;
        return false;
    }

    if (!validateIpv4(asset.ip)) {
        return false;
    }

    if (asset.type != "Server" && asset.type != "Workstation" && asset.type != "Router" && asset.type != "Switch") {
        std::cout << color::BOLD_RED << "[!] Invalid Device Type\n" << color::RESET;
        return false;
    }

    if (asset.status != "Offline" && asset.status != "Online") {
        std::cout << color::BOLD_RED << "[!] Invalid Status!\n" << color::RESET;
        return false;
    }

    return true;
}


void processAsset(std::vector<Asset>& assets, const Asset& incoming, ImportStats& stats) {
    for (Asset& asset : assets) {
        bool hostnameMatch = asset.hostname == incoming.hostname;
        bool ipMatch = asset.ip == incoming.ip;

        if (hostnameMatch && ipMatch) {
            bool changed = false;
            if (asset.os != incoming.os) {
                asset.os = incoming.os;
                changed = true;
            }
            
            if (asset.type != incoming.type) {
                asset.type = incoming.type;
                changed = true;
            }

            if (asset.status != incoming.status) {
                asset.status = incoming.status;
                changed = true;
            }
            

            if (changed == true) {
                std::cout << color::GREEN << "[!] An update to existing host has been made!\n" << color::RESET;
                stats.updated++;
                return;
            }
            else {
                std::cout << color::YELLOW << "[!] Duplicate!\n" << color::RESET;
                stats.duplicates++;
                return;
            }
        }
        else if (hostnameMatch || ipMatch) {
            std::cout << color::BOLD_RED << "[!] Conflict occurred\n" << color::RESET;
            stats.conflicts++;
            return;
        }
    }
    assets.push_back(incoming);
    std::cout << color::GREEN << "[+] New asset imported!\n" << color::RESET;
    stats.imported++;
}

void importAssets(const std::string& filepath, std::vector<Asset>& assets, ImportStats& stats) {
    std::ifstream csv(filepath);
    std::string line;
    if (!csv.is_open()) {
        std::cout << color::BOLD_RED << "[!] CSV Cannot open!\n" << color::RESET;
        return;
    }

    if (!getline(csv,line) || line.empty()) {
        std::cout << color::BOLD_RED << "[!] CSV file is empty or header cannot be read!\n" << color::RESET;
        return;
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    } 

    if (line != "hostname,ip,os,type,status") {
        std::cout << "[!] Invalid CSV header!\n";
        return;
    }

    while (std::getline(csv, line)) {
        if (!line.empty() && line.back() == '\r') {
             line.pop_back();
        }
        stats.processed++;
        
        Asset incoming;

        if (!parseAsset(line, incoming)) {
            std::cout << color::BOLD_RED << "[!] Parsing failed!\n" << color::RESET;
            stats.invalid++;
            continue;
        }

        if (!validateAsset(incoming)) {
            stats.invalid++;
            continue;
        }

        processAsset(assets, incoming, stats);
    }

    if (csv.bad() || (!csv.eof() && csv.fail())) {
        std::cout << color::BOLD_RED << "[!] I/O error!\n" << color::RESET;
    } 
}

void displayAssets(const std::vector<Asset>& assets) {
    if (assets.size() == 0) {
        std::cout << color::BOLD_RED << "[!] Inventory is empty!\n" << color::RESET;
        return;
    }

    int array = 1;

    for (const Asset& asset : assets) {
        std::cout << color::WHITE;
        std::cout << "[" << array << "]" << "\n";
        std::cout << "Hostname: " << asset.hostname << "\n";
        std::cout << "IP: " << asset.ip << "\n";
        std::cout << "OS: " << asset.os << "\n";
        std::cout << "Type: " << asset.type << "\n";
        std::cout << "Status: " << asset.status << "\n";
        std::cout << "\n" << color::RESET;
        array++;
    }
    std::cout << "Total Assets: " << assets.size() << "\n";
}

void displayStats(const ImportStats& stats) {
    std::cout << color::GREEN;
    std::cout << "Processed: " << stats.processed << "\n";
    std::cout << "Imported: " << stats.imported << "\n";
    std::cout << "Updated: " << stats.updated << "\n";
    std::cout << "Duplicates: " << stats.duplicates << "\n";
    std::cout << "Conflicts: " << stats.conflicts << "\n";
    std::cout << "Invalid: " << stats.invalid << "\n";
    std::cout << color::RESET;
}

void menu(const std::vector<Asset>& assets, const ImportStats& stats) {
    std::cout << "============= CTPT01 CSV ASSET IMPORTER =============\n";
    std::cout << "\n";

    std::cout << "[01] Import additional CSV file\n";
    std::cout << "[02] Display asset inventory\n";
    std::cout << "[03] Display import statistics\n";
    std::cout << color::RED << "[00] Exit Program\n" << color::RESET;
    std::cout << "\n";
    std::cout << color::GRAY << "Assets in memory: " << assets.size() << color::RESET << "\n";
    std::cout << color::GRAY << "Processed records: " << stats.processed << color::RESET << "\n";
}

int main() {
    std::vector<Asset> assets;
    ImportStats stats;

    while (assets.empty()) {
       std::string filepath = Directory();
        if (std::cin.eof()) {
            std::cout << color::BOLD_RED << "[!] End of input. Exiting...\n" << color::RESET;
            return 0;
        }
        if (!std::cin) {
            std::cout << "[!] Input stream error!\n";
            return 1;
        }
        if (filepath == "0") {
         return 0;
        }
        if (filepath.empty()) {
            continue;
        }
        importAssets(filepath, assets, stats);
    }


    while (true) {
        std::string choice;
        menu(assets, stats);
        std::cout << "> ";
        if (!getline(std::cin, choice)) {
            std::cout << color::BOLD_RED << "[!] INPUT READ ERROR!\n" << color::RESET;
            return 0;
        }
        if (choice.empty()) {
            std::cout << color::BOLD_RED << "[!] Invalid choice!\n" << color::RESET;
            continue;
        }

        if (choice == "1") {
            std::string filepath = Directory();
            if (std::cin.eof()) {
                std::cout << color::BOLD_RED << "[!] End of input. Exiting...\n" << color::RESET;
                return 0;
            }
            if (!std::cin) {
                std::cout << "[!] Input stream error!\n";
                return 1;
            }
            if (filepath == "0") {
                return 0;
            }
            if (filepath.empty()) {
                continue;
            }
            importAssets(filepath, assets, stats);
        }
        else if (choice == "2") {
            displayAssets(assets);
        }
        else if (choice == "3") {
            displayStats(stats);
        }
        else if (choice == "0") {
            std::cout << color::RED << "Exiting..\n" << color::RESET;
            return 0;
        }
        else {
            std::cout << color::BOLD_RED << "[!] Invalid Choice!\n" << color::RESET;
        }
    }
}
