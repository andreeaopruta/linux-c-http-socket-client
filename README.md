# Linux C IPv4 HTTP Socket Client

## Project Overview
This project is a client application designed to run on a Linux workstation. It utilizes IPv4 and TCP protocols to connect to an Internet Web server and download its default page. The application demonstrates low-level network programming by manually handling socket creation, DNS resolution, and raw HTTP communication without relying on high-level libraries.

## Application Flow & Code Structure
The program is built around a continuous interactive loop with a state variable tracking the connection status to prevent invalid socket operations. The internal logic follows these main stages:

### 1. DNS Resolution & Setup
Before entering the menu, the application uses the `gethostbyname` function to resolve the target hostname (e.g., `www.yahoo.com`) into an IPv4 address. It then configures the `sockaddr_in` structure, setting the address family to `AF_INET` and converting port 80 to network byte order using `htons`.

### 2. Interactive Menu (The Main Loop)
The core of the application is a switch statement handling four distinct user choices:

* **Case 1: Create Socket & Connect**
  If not already connected, the program requests a file descriptor from the OS using `socket(AF_INET, SOCK_STREAM, 0)` to enable TCP communication. It then initiates the physical link to the server using the `connect` function. If successful, the internal state updates to connected.

* **Case 2: Close Connection**
  If a connection exists, the program safely terminates the communication channel using the `close` function, freeing the descriptor and resetting the state to disconnected.

* **Case 3: HTTP Request & Data Reception**
  This case handles the actual data transfer:
  * **Send:** It transmits a raw, properly formatted HTTP command (`GET / HTTP/1.0\r\n\r\n`) using the `send` function.
  * **Receive:** Because a webpage is sent in multiple network packets, the program uses a `while ((n = recv(...)) > 0)` loop to read the incoming data in chunks. 
  * **Process & Save:** Each chunk is manually null-terminated (`buf[n] = '\0'`) to prevent buffer overruns. The data is immediately printed to the standard output and appended to a local file named `index.html` using standard file I/O operations.
  * **Auto-Disconnect:** Because HTTP/1.0 is stateless, the server drops the connection after serving the file. The client mirrors this by calling `close` on the socket descriptor and updating the connection state.

* **Case 4: Application Exit**
  Performs a final check: if a socket is still open, it calls `close` to prevent resource leaks before exiting the application cleanly.

## Technical Details
* **Language:** Written entirely in standard C.
* **Compiler:** Designed to be compiled using the `gcc` compiler on Linux environments (e.g., CentOS).
* **Networking APIs:** Utilizes POSIX sockets (`<sys/socket.h>`, `<netinet/in.h>`) and network database operations (`gethostbyname`) for DNS resolution.

## How to Compile and Run
1. Open a Linux terminal.
2. Compile the source code using gcc:
   ```bash
   gcc client.c -o web_client
