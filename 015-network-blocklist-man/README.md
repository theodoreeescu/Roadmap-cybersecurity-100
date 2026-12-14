# 015. CTPT01 Network Blocklist Manager v1.0

- CLI-based network blocklist management tool written in C++.
- Supports adding, removing, searching and displaying blocked IPv4 addresses.
- Uses `std::vector` for dynamic storage of IP addresses and associated reasons.
- Implements IPv4 validation, duplicate detection and delimiter validation.
- Loads and saves blocklist entries using persistent text file storage.
- Handles empty and malformed entries, with detailed processing statistics.
- Implements stream error handling and overwrite confirmation to prevent accidental data loss.
- Uses const references for read-only operations and modular functions for improved code maintainability.