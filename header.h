#ifndef _HEADER_H_
#define _HEADER_H_

#define PORTS_COUNT 10

// Define an array of 10 ports
static const int PORTS[PORTS_COUNT] = { 8000, 8001, 8002, 8003, 8004, 8005, 8006, 8007, 8008, 8009 };

// Define a function to get the port number based on the command-line arguments or a random port
int get_port_number(int argc, char *argv[]);

#endif // _HEADER_H_