#include <iostream>
#include <sys/socket.h>   // For using sockets
#include <unistd.h>       //
#include <netinet/in.h>     // Gives sockaddr_in
#include <arpa/inet.h>      // For inetpton
#include <_ctype.h>
#include <thread>
#include <vector>
using namespace std;


/*

    Steps we will be covering - Windows Specific - For mac, we have different steps.
   ----------------------------

    1. Initialise Winsock Library

    2. Create the Socket

    3. Get IP and Port

    4. Bind Ip/Port with the socket

    5. Listen on the socket

    6. Accept (Blocking)

    7. Receive and send

    8. Close
*/


void InteractWithClient(int clientSocket,vector<int>&clients)
{
    char buffer[4096];
    while(1)
    {
        int bytes_recvd = recv(clientSocket,buffer,sizeof(buffer),0);
        if(bytes_recvd <= 0)
        {
            cout<<"Client Disconnected"<<endl;
            break;
        }
        string message(buffer,bytes_recvd);
        cout<<"Message from client : "<<message<<endl;

        for(auto client : clients)
        {
            if(client != clientSocket)
            send(client,message.c_str(),message.length(),0);
        }
    }    

    auto it = find(clients.begin(),clients.end(),clientSocket);

    if(it != clients.end())
    {
        clients.erase(it);
    }
    close(clientSocket);
}

int main()
{
    int listenSocket = socket(AF_INET,SOCK_STREAM,0);
    if(listenSocket == 1)
    {
        cout<<"Socket creation Failed"<<endl;
    }

    // Creating address structure;
    int port = 12345;
    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(port);

    // Convert the ip address (0.0.0.0) and put it inside the sin_family in binary format

    int result = inet_pton(AF_INET, "0.0.0.0", &serveraddr.sin_addr);
    if (result != 1) {
        if (result == 0) {
            cout << "Invalid IP address format" << endl;
        } else {
            perror("inet_pton error");
        }
        close(listenSocket);
        return 1;
    }

    // Bind Code

    if(::bind(listenSocket,reinterpret_cast<sockaddr*>(&serveraddr),sizeof(serveraddr)) == -1)
    {
        cout<<"Binding Error"<<endl;
        close(listenSocket);
        return 1;
    }

    // Listen

    if (listen(listenSocket, SOMAXCONN) == -1) 
    {
        cout<<"Listen Failed"<<endl;
        close(listenSocket);
        return 1;
    }   

    cout<<"Listening started on port : "<<port<<endl;

    vector<int> clients;

    // Accept
    while(1)
    {
        int clientSocket = accept(listenSocket,nullptr,nullptr);
        if(clientSocket == -1)
        {
            cout<<"Invalid clientSocket"<<endl;
            close(listenSocket);
            return 1;
        }
        clients.push_back(clientSocket);
        thread t1(InteractWithClient,clientSocket,std::ref(clients));
        t1.detach();
    }
    // int clientSocket = accept(listenSocket,nullptr,nullptr);
    // if(clientSocket == -1)
    // {
    //     cout<<"Invalid clientSocket"<<endl;
    //     close(listenSocket);
    //     return 1;
    // }

    // thread t1(InteractWithClient,clientSocket);

    // Receive
    // char buffer[4096];
    // int bytes_recvd = recv(clientSocket,buffer,sizeof(buffer),0);

    // string message(buffer,bytes_recvd);
    // cout<<"Message from client : "<<message<<endl;
    
    // close(clientSocket);

    close(listenSocket);

    return 0;
}