# 014. CTPT01 CSV Asset Importer v1.0

- Imports and validates CSV-based asset records using a modular processing pipeline.
- Validates the CSV header, mandatory fields, IPv4 addresses, device types, and statuses.
- Uses std::vector<Asset> to maintain an in-memory asset inventory.
- Detects duplicates and hostname/IP conflicts, and updates existing assets field by field.
- Tracks processed, imported, updated, duplicate, conflicting, and invalid records.
- Supports LF and CRLF line endings, filesystem checks, and an interactive ANSI-colored CLI.

## Architecture

![Architecture](architecture/arh_diagram.png)