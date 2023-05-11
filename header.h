#define PORTS_COUNT 10

// Define an array of 10 ports
static const int PORTS[PORTS_COUNT] = { 9000, 9001, 9002, 9003, 9004, 9005, 9006, 9007, 9008, 9009 };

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