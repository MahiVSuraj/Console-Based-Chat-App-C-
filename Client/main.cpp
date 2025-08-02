#include <iostream>
#include <sys/socket.h>   // For using sockets
#include <unistd.h>       //
#include <netinet/in.h>     // Gives sockaddr_in
#include <arpa/inet.h>      // For inetpton
#include <_ctype.h>
#include <thread>
using namespace std;

/*
        1. Intialise socket
        2. create Socket
        3. connect to the server
        4. send/receive
        5. close the socket
*/

void sendMessage(int s)
{
    cout<<"Enter your name : ";
    string name;
    getline(cin,name);
    string message;
    while(1)
    {
        getline(cin,message);
        string msg = name + " : " + message;
        int bytes_sent = send(s,msg.c_str(),msg.length(),0);
        if(bytes_sent == -1)
        {
            cout<<"Error while sending message"<<endl;
            break;
        }
        if(message == "quit")
        {
            cout<<"Stopping the app...";
            break;
        }
    }
    close(s);
}

void ReceiveMessage(int s)
{
    char buffer[4096];
    int recv_len;
    string msg="";
    while(1)
    {
        recv_len = recv(s,buffer,sizeof(buffer),0);
        if(recv_len <= 0)
        {
            cout<<"Disconnected from the server...";
            break;
        }
        else
        {
            msg = string(buffer,recv_len);
            cout<<msg<<endl;
        }
    }
    close(s);
}

int main()
{
    int sock = socket(AF_INET,SOCK_STREAM,0);
    
    if(sock == -1)
    {
        cout<<"Invalid Socket Created" <<endl;
        close(sock);
        return 1;
    }

    string serveraddress = "127.0.0.1";
    int port = 12345;
    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(port);

    inet_pton(AF_INET,serveraddress.c_str(),&serveraddr.sin_addr);



    int c = connect(sock,reinterpret_cast<sockaddr*>(&serveraddr),sizeof(serveraddr));
    if(c == -1)
    {
        cout<<"Failed to connect to server"<<endl;
        close(sock);
        return 1;
    }

    cout<<"Successfully connected to server"<<endl;

    thread senderThread(sendMessage,sock);
    thread receiverThread(ReceiveMessage,sock);
    
    senderThread.join();
    receiverThread.join();


    // string message = "Hello there";
    // int bytes_sent = send(sock,message.c_str(),message.length(),0);
    // if(bytes_sent == -1)
    // {
    //     cout<<"There was a problem in sending"<<endl;
    //     close(sock);
    //     return 1;
    // }

    
    return 0;
}