# Cloud Services Billing System (INET 3101 Capstone)

## Problem Statement
Cloud providers need a reliable way to track customer resource usage across compute, storage, and network traffic and generate accurate invoices. This application implements a C-based billing and usage-tracking system that persists customer accounts in a `gdbm` database, supports UDP metering ingestion, and exports billing records and audit logs.

## Design and Architecture Details
- **Domain & Billing Logic (`billing.h`, `billing.c`):** Defines the `Account` structure and calculates usage charges across CPU hours, memory GB-hours, floored storage GBs, and outbound network MBs (with inbound network traffic treated as free). Also handles CSV invoice exports and timestamped audit logging.
- **Persistence Layer (`storage.h`, `storage.c`):** Uses GNU `gdbm` (`gdbm_open`, `gdbm_store`, `gdbm_fetch`, `gdbm_delete`, `gdbm_firstkey`/`gdbm_nextkey`) to provide full CRUD operations on `Account` records keyed by account ID.
- **Networking & CLI (`net.h`, `net.c`, `main.c`):** Provides a CLI menu with flag support (`--db`, `--log`, `--port`) and a UDP socket listener to ingest usage updates from metering agents.

## Pros and Cons of Your Solution
- **Pros:** Modular separation between billing calculations, `gdbm` storage, networking, and CLI; persistent storage across runs; straightforward build via `Makefile`.
- **Cons:** Fixed-size `char` buffers in `Account` limit string lengths; single-process UDP loop and file-level `gdbm` opens could face contention under high concurrency; lacks authentication on UDP metering packets. Future improvements would add multi-threading/locking, JSON export, and log rotation.

## Demo Video
https://github.com/user-attachments/assets/f6049edf-923f-4910-bbda-90ec2d8ab2fe

