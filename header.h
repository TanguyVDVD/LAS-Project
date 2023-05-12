#define PORTS_COUNT 10

// Define an array of 10 ports
static const int PORTS[PORTS_COUNT] = { 8000, 8001, 8002, 8003, 8004, 8005, 8006, 8007, 8008, 8009 };

// Define a function to get the port number based on the command-line arguments or a random port
int get_port_number(int argc, char *argv[]) {
    int port_number;

    // If a port number is specified as a command-line argument, use that port
    if (argc > 1) {
        port_number = atoi(argv[1]);
    }
    // Otherwise, select a random port from the list of 10 ports
    else {
        
        int index = rand() % PORTS_COUNT;
        port_number = PORTS[index];
    }

    return port_number;
}