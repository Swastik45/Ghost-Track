# Ghost-Trace: Multi-threaded OSINT Auditor

**Ghost-Trace** is a high-performance digital footprint auditor written in C. It leverages POSIX threads and `libcurl` to conduct parallelized searches for specific usernames across modern web platforms. Unlike standard scrapers, it emphasizes **data integrity** through signed audit trails and mutex-synchronized logging.

## 🛠 Systems Architecture

The project is built with a modular "Systems Auditor" philosophy, separating network logic from data persistence:

* **Concurrency Engine (`pthreads`):** Utilizes a worker-thread model to perform asynchronous network probes. This reduces total audit time for 50+ targets to under 10 seconds by eliminating idle CPU time during I/O wait.
* **Protocol Layer (`libcurl`):** Implements a modern HTTPS stack. This allows the tool to handle SSL/TLS handshakes, 301/302 redirects, and User-Agent spoofing to bypass basic bot-detection on platforms like GitHub and Instagram.
* **Integrity Module (`auditor.c`):** Features a thread-safe logging system protected by **pthread mutexes**. It generates a hexadecimal `INTEGRITY_SIGNATURE` (checksum) for every audit session to ensure the log hasn't been tampered with post-audit.
* **Memory Safety:** Employs explicit heap management (`malloc`/`free`) and `snprintf` to prevent buffer overflows, a critical consideration for C-based security tools.

## 🚀 Features

* **Parallel Auditing:** Scans dozens of targets simultaneously using a multi-threaded pool.
* **Modern HTTPS Support:** Full compatibility with secure platforms via the `libcurl` engine.
* **Race-Condition Protection:** Mutex-locked file I/O prevents log corruption during high-concurrency writes.
* **Modular Design:** Separate headers (`.h`) and source files (`.c`) for a clean, professional codebase.
* **Verification Seal:** Every audit report is signed with a unique checksum based on the scan results.

## 📋 Prerequisites

To build Ghost-Trace, you need the GCC compiler and the `libcurl` development library.

```bash
# On Ubuntu/Debian
sudo apt-get install libcurl4-openssl-dev

# On macOS (with Homebrew)
brew install curl

# On other systems, install libcurl development headers accordingly
```

## 🏗 Installation & Building

1. **Clone the repository:**
   ```bash
   git clone <repository-url>
   cd ghost-track
   ```

2. **Build the project:**
   ```bash
   make
   ```
   This will compile the source code and create the executable in the `build/` directory.

## 🚀 Usage

Run the auditor with a username to search across configured platforms:

```bash
./build/ghost-track <username>
```

### Example

```bash
./build/ghost-track john_doe
```

The tool will perform parallel searches across platforms listed in `targets.txt` and display results in the terminal. Audit logs are saved in `logs/audit_trail.txt` with integrity signatures.

### Adding Custom Targets

Edit `targets.txt` to add or remove platforms for auditing. Each line should contain a domain (e.g., `example.com`).

## 📁 Project Structure

- `src/`: Source code files
- `include/`: Header files
- `build/`: Compiled executable
- `logs/`: Audit logs and integrity signatures
- `targets.txt`: List of platforms to audit
- `Makefile`: Build configuration

## 🔒 Security & Integrity

- All audit results are logged with thread-safe mutex protection
- Each session generates a unique integrity signature to verify log authenticity
- HTTPS-only connections ensure secure data transmission