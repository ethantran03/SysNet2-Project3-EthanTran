#include <iostream>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main(int argc, char* argv[]) {
    int socketFileDescriptor, connectionFileDescriptor;
    struct sockaddr_in socketIPandPort;
    char buffer[1024];

    socketFileDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    socketIPandPort.sin_family = AF_INET;

    if (argc == 2) {
        socketIPandPort.sin_addr.s_addr = INADDR_ANY;
        socketIPandPort.sin_port = htons(stoi(argv[1]));
        bind(socketFileDescriptor, (struct sockaddr*)&socketIPandPort, sizeof(socketIPandPort));
        listen(socketFileDescriptor, 5);
        connectionFileDescriptor = accept(socketFileDescriptor, NULL, NULL);

        while (true) {
            memset(buffer, 0, 1024);
            read(connectionFileDescriptor, buffer, 1024);
            cout << "Friend: " << buffer << endl;

            cout << "You: ";
            cin.getline(buffer, 1024);
            write(connectionFileDescriptor, buffer, strlen(buffer));
        }
    }
    else {
        socketIPandPort.sin_addr.s_addr = inet_addr(argv[1]);
        socketIPandPort.sin_port = htons(stoi(argv[2]));
        connect(socketFileDescriptor, (struct sockaddr*)&socketIPandPort, sizeof(socketIPandPort));
        connectionFileDescriptor = socketFileDescriptor;

        while (true) {
            cout << "You: ";
            cin.getline(buffer, 1024);
            write(connectionFileDescriptor, buffer, strlen(buffer));

            memset(buffer, 0, 1024);
            read(connectionFileDescriptor, buffer, 1024);
            cout << "Friend: " << buffer << endl;
        }
    }

    return 0;
}