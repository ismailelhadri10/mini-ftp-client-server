# Mini FTP Client-Server

A simple file transfer application developed in *C* using *TCP sockets* on Linux as part of a Distributed Programming university project.

## Project Overview

Mini FTP is a client-server application that allows a client to communicate with a remote server and perform basic file operations over a TCP connection.

## Features

- [x] TCP client-server communication
- [x] List files available on the server
- [x] Upload files from client to server
- [x] Download files from server to client
- [x] Disconnect from the server

## Technologies

- C Programming Language
- TCP/IP
- BSD Sockets
- Linux (Ubuntu)
- GCC Compiler

## Project Structure

mini-ftp-client-server/
│
├── clientFTP.c
├── serveurFTP.c
│
├── fichiers_serveur/
│   └── Server files
│
└── README.md

## Requirements

- Linux operating system
- GCC compiler
- Basic TCP networking support

## Compilation

Compile the server:

gcc serveurFTP.c -o serveurFTP

Compile the client:

gcc clientFTP.c -o clientFTP

## Execution

### 1. Start the server

Open a terminal and execute:

./serveurFTP

### 2. Start the client

Open another terminal and execute:

./clientFTP

The client connects to the server using:

- IP Address: `127.0.0.1`
- Port: `5000`
- Protocol: TCP

## Client Menu

========== CLIENT FTP ==========

1. List directory contents
2. Upload a file
3. Download a file
4. Quit

Choice:

## Learning Objectives

This project demonstrates the fundamentals of distributed programming using TCP sockets, including:

- Client-server architecture
- Socket creation and configuration
- Establishing TCP connections
- Sending and receiving data
- Basic file management and transfer

## Author

Developed as part of a university Distributed Programming project.

## License

This project is intended for educational purposes.
