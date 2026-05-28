# Mispot

Mispot is a lightweight self-hosted cloud storage server focused on simplicity and ease of use.

Use an old computer, smartphone, or any Linux machine as your own personal cloud server.

## Features

- File upload
- File download
- File listing
- File deletion
- IPv6 support
- Lightweight architecture
- Self-hosted

---

# Installation

## Dependencies

- GCC or Clang
- CMake
- Linux system

## Build

```bash
git clone https://github.com/NathanMelegari/mispot.git
cd mispot

mkdir build
cd build

cmake ..
make
```

---

# Usage

## Start server

```bash
mispot -d
```

## Client mode

```bash
mispot -c [IP] [ACTION]
```

Example:

```bash
mispot -c ::1 --list
```

---

# Commands

## Modes

- `-d` : Start server mode
- `-c` : Client mode

## Actions

- `--put=file.txt`
  Upload a file to the server

- `--get=file.txt`
  Download a file from the server

- `--list`
  List all files stored on the server

- `--delete=file.txt`
  Delete a file from the server

---

# Why Mispot?

Mispot was created to provide a simple and lightweight personal cloud storage solution.

Store your files on your own hardware and access them remotely from another machine.

---

# Roadmap

- TLS support
- Separate `mispotd` and `mispotc`
- Improved network protocol
- Authentication system
- Multi-client threading
- Better error handling
