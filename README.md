# Linux C IPv4 HTTP Socket Client

## Project Overview
[cite_start]This project is a "client" program designed to run on a Linux workstation[cite: 1]. [cite_start]It utilizes IPv4 and TCP protocols to connect to an Internet Web server and download its default page[cite: 1]. [cite_start]The application demonstrates low-level network programming by manually handling socket creation, DNS resolution, and raw HTTP communication[cite: 1].

## Application Flow & Code Structure
The program is built around a continuous interactive loop with a state variable (`conectat`) to track the connection status and prevent invalid socket operations. The internal logic follows these main stages:

### 1. DNS Resolution & Setup
[cite_start]Before entering the menu, the application uses `gethostbyname()` to resolve the hardcoded hostname (e.g., `www.yahoo.com`) into an IPv4 address[cite: 303, 306]. [cite_start]It then configures the `sockaddr_in` structure, setting the address family to `AF_INET` and converting port 80 to network byte order using `htons()`[cite: 309, 310].

### 2. Interactive Menu (The Main Loop)
[cite_start]The core of the application is a `switch` statement handling four distinct user choices[cite: 311, 312, 315]:

* **Case 1: Create Socket & Connect**
  [cite_start]If not already connected, the program requests a file descriptor from the OS using `socket(AF_INET, SOCK_STREAM, 0)` to enable TCP communication[cite: 316]. [cite_start]It then initiates the physical link to the server using the `connect()` function[cite: 319, 320]. [cite_start]If successful, the internal state updates to "Connected"[cite: 321, 322].

* **Case 2: Close Connection**
  [cite_start]If a connection exists, the program safely terminates the communication channel using the `close(sockfd)` function, freeing the descriptor and resetting the state to "Disconnected"[cite: 324, 325, 326].

* **Case 3: HTTP Request & Data Reception**
  This case handles the actual data transfer:
  * [cite_start]**Send:** It transmits a raw, properly formatted HTTP command (`GET / HTTP/1.0\r\n\r\n`) using the `send()` function[cite: 329, 330].
  * [cite_start]**Receive:** Because a webpage is sent in multiple network packets, the program uses a `while ((n = recv(...)) > 0)` loop to read the incoming data in chunks[cite: 335, 339]. 
  * [cite_start]**Process & Save:** Each chunk is manually null-terminated (`buf[n] = '\0'`) to prevent buffer overruns[cite: 340, 341]. [cite_start]The data is immediately printed to the standard output and appended to a local file named `index.html` using `fprintf()`[cite: 341, 342].
  * **Auto-Disconnect:** Because HTTP/1.0 is stateless, the server drops the connection after serving the file. [cite_start]The client mirrors this by calling `close(sockfd)` and updating the connection state[cite: 349, 350, 351].

* **Case 4: Application Exit**
  [cite_start]Performs a final check: if a socket is still open, it calls `close(sockfd)` to prevent resource leaks before exiting the application cleanly[cite: 354, 355].

## Technical Details
* [cite_start]**Language:** Written entirely in standard C[cite: 1].
* [cite_start]**Compiler:** Designed to be compiled using the `gcc` compiler on Linux environments (e.g., CentOS 6)[cite: 1].
* [cite_start]**Networking APIs:** Utilizes POSIX sockets (`<sys/socket.h>`, `<netinet/in.h>`) and network database operations (`gethostbyname`) for DNS resolution[cite: 299].

## How to Compile and Run
1. Open a Linux terminal.
2. Compile the source code using gcc:
   ```bash
   gcc client.c -o web_client
