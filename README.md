# Multithreaded Web Proxy Server in C

## Project Overview

This project implements a simple multithreaded web proxy server using C, POSIX sockets, and Pthreads. The client sends a webpage URL to the proxy server, which downloads the webpage using the `curl` command and returns the HTML content to the client. The client then stores the received webpage locally as an HTML file.

The server is capable of handling multiple clients simultaneously using threads.

---

## Features

- TCP Socket Programming
- Client-Server Architecture
- Multithreaded Server using Pthreads
- Downloads webpages using `curl`
- Supports HTTP and HTTPS URLs
- Saves webpage as an HTML file
- Handles multiple client requests concurrently

---

---

## Requirements

- Linux (Ubuntu Recommended)
- GCC Compiler
- POSIX Threads Library (pthread)
- curl installed

Check curl installation:

```bash
curl --version
```

Install curl if needed:

```bash
sudo apt update
sudo apt install curl
```

---

## Compilation

### Compile Server

```bash
gcc server.c -o server -pthread
```

### Compile Client

```bash
gcc client.c -o client
```

---

## Running the Project

### Step 1: Start the Server

```bash
./server
```

Output:

```
[*] Proxy Server running on port 8080...
```

---

### Step 2: Run the Client

Open another terminal.

```bash
./client
```

Example:

```
Enter the URL (with http/https):
https://example.com
```

---

## Sample Output

### Server

```
[*] Proxy Server running on port 8080...
[+] Client connected.
[+] URL received: https://example.com
[-] Connection closed.
```

### Client

```
Enter the URL (with http/https):
https://example.com

[+] Saved output as index.html
```

---

## Working Procedure

### Client

1. Creates a TCP socket.
2. Connects to the proxy server on port **8080**.
3. Reads a webpage URL from the user.
4. Sends the URL to the server.
5. Receives webpage content.
6. Saves the content as an HTML file.
7. Closes the connection.

---

### Server

1. Creates a TCP server socket.
2. Binds to port **8080**.
3. Waits for client connections.
4. Creates a new thread for every client.
5. Receives the requested URL.
6. Executes:

```bash
curl -s -L "URL" -o temp.html
```

7. Opens the downloaded HTML file.
8. Sends the HTML content back to the client.
9. Closes the client connection.

---

## Socket Functions Used

| Function | Purpose |
|----------|---------|
| socket() | Create socket |
| bind() | Bind socket to port |
| listen() | Listen for clients |
| accept() | Accept client connection |
| connect() | Client connects to server |
| send() | Send data |
| recv() | Receive data |
| close() | Close socket |

---

## Thread Functions Used

| Function | Purpose |
|----------|---------|
| pthread_create() | Create a new thread |
| pthread_detach() | Automatically release thread resources |

---

## External Command Used

The server downloads webpages using:

```bash
curl -s -L "URL" -o temp.html
```

Options:

- `-s` Silent mode
- `-L` Follow redirects
- `-o` Save output to file

---

## Example

Input:

```
https://www.wikipedia.org
```

Client saves:

```
index.html
```

Input:

```
https://example.com/page
```

Client saves:

```
page.html
```

---

## Limitations

- Downloads only HTML content.
- Uses a fixed temporary file (`temp.html`), which may cause conflicts when multiple clients access the server simultaneously.
- Does not cache webpages.
- No encryption between client and server.
- No URL validation.
- No error handling for invalid URLs beyond curl failure.

---

## Future Enhancements

- Add webpage caching.
- Use unique temporary files per client.
- Support HTTP proxy requests directly.
- Implement logging.
- Add SSL/TLS support.
- Improve error handling.
- Support downloading images, CSS, and JavaScript.
- Add request filtering and blacklist support.

---

## Technologies Used

- C Programming
- POSIX Socket API
- POSIX Threads (Pthreads)
- Linux System Calls
- curl Utility

