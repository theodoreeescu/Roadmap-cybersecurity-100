# 013. CTPT01 Brute Force Detector v1.0

- Analyzes authentication logs and detects potential brute-force attacks.
- Extracts authentication statuses and IPv4 addresses through character-by-character parsing.
- Implements strict log format validation and IPv4 address validation.
- Aggregates successful and failed authentication attempts per unique IP address.
- Uses Linear Search and an array of structures for host management.
- Generates security alerts based on a user-defined detection threshold.
- Produces statistical reports, including invalid entries and dropped events.
- Implements filesystem error handling, I/O error detection, and array capacity protection.
- Uses ANSI escape sequences for a color-coded CLI.

Dev NOTES: Also I added some new stuff to new projects. Arhitecture diagram, for each project from now on
