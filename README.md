# Console-Based-Chat-App-C++
# 🧠 Console-Based Chat Application (C++ | Sockets | Multithreading)

A lightweight, multi-client console chat application built using **C++**, **POSIX sockets**, and **threads**. This project allows multiple clients to connect to a server and exchange real-time messages with each other in a broadcast-style setup.

---

## 🚀 Features

- 📡 TCP socket-based communication
- 🧵 Multithreaded client and server architecture
- 🗣️ Real-time message broadcasting to all connected clients
- 🔌 Graceful client disconnection handling
- 🖥️ Built on macOS (POSIX-compliant) — easily portable to Linux

---

## 📦 File Structure

. <br>
├── Client <br>
&nbsp;&nbsp;&nbsp; ├──client.cpp # Chat client code <br>
├── Server <br>
&nbsp;&nbsp;&nbsp;     ├──server.cpp # Chat server code <br>
└── README.md # Project overview and instructions


---

## 🧰 Technologies Used

- C++ (Standard Libraries)
- POSIX Sockets (`<sys/socket.h>`, `<arpa/inet.h>`, `<unistd.h>`)
- Multithreading (`<thread>`)
- STL containers and synchronization (`std::vector`, `std::ref`)

---

## 🛠️ Compilation & Usage

### 🧑‍💻 Prerequisites

- macOS or Linux environment with clang++
- Terminal access

### 🔨 Compile

```bash
clang++ -std=c++17 main.cpp - for macOS - both the files (server and client)


# Sample run

Client Terminal:
Enter your name: Suraj
Suraj : Hello everyone!
Suraj : quit
Stopping the app...

Other Client Terminal:
Suraj : Hello everyone!
