# Security Toolkit (C++)

A comprehensive C++ toolkit for various security-related testing operations including password generation, strength validation, dictionary attacks, brute-force attacks, and performance benchmarking.

## Features

- **Secure Password Generator**: Generates cryptographically secure passwords matching complex criteria (uppercase, lowercase, digits, special characters).
- **Password Strength Validator**: Audits passwords against length, required character types, common sequential patterns, and a built-in blacklist.
- **Dictionary Attack**: Attempts to crack a target password using a provided wordlist. Supports optional rule-based mutations and standard hashing algorithms (MD5, SHA1, SHA256).
- **Brute-Force Attack**: Attempts to crack a target password by trying all possible combinations up to a specified maximum length.
- **Performance Benchmarking**: Benchmarks the performance of the toolkit's various operations.

## Building the Project

Ensure you have MinGW or a standard GCC/G++ environment installed. To build the toolkit, run the following command from the root directory:

```bash
g++ main.cpp attacks/*.cpp benchmark/*.cpp core/*.cpp crypto/*.cpp rules/*.cpp utils/*.cpp -Wno-unused-result -o toolkit
```

## Usage Instructions

After compilation, an executable named `toolkit` (or `toolkit.exe` on Windows) will be created.

### 1. Dictionary Attack
Crack a password using a provided text file (wordlist).

**Syntax:**
```bash
./toolkit dictionary <target> <file> [--rules] [--hash md5|sha1|sha256]
```
**Example:**
```bash
./toolkit dictionary password123 data/wordlist.txt --rules --hash md5
```

### 2. Brute-Force Attack
Crack a password by trying all combinations up to a max length.

**Syntax:**
```bash
./toolkit brute <target> <max_length> [--hash md5|sha1|sha256]
```
**Example:**
```bash
./toolkit brute targetHashString 5 --hash sha256
```

### 3. Generate Secure Password
Generate a highly randomized, cryptographically secure password of a specified length (minimum 8 characters).

**Syntax:**
```bash
./toolkit generate <length>
```
**Example:**
```bash
./toolkit generate 16
```

### 4. Validate Password Strength
Audit a password against security policies (length, categories, predictability, and blacklist).

**Syntax:**
```bash
./toolkit validate <password>
```
**Example:**
```bash
./toolkit validate StrongPass123!
```

### 5. Run Benchmarks
Test the raw execution speed and efficiency of the toolkit on your hardware.

**Syntax:**
```bash
./toolkit benchmark
```

## Disclaimer
This tool is intended for **educational and authorized auditing purposes only**. The developers assume no liability for misuse.
