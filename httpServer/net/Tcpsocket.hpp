/*main purpose of this file is to provide an socket for the process to communicate with other process it creates the socket binds to the other process , listens it and recevies and send data as well all this function logic is return here*/


#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
#include <stdexcept>
#include <locale>
#include <codecvt>


namespace net{
    class TcpSocket{
        private: SOCKET handle_;
        public:
        std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
        // it intialises the handle_ variable with -1 but as SOCKET is usigned int we use INVALI...
        TcpSocket(): handle_(INVALID_SOCKET) {};

        // explicit keyword prevents the automatic data type convdrsion 
        explicit TcpSocket(SOCKET handle): handle_(handle) {};

        // look for what this close func do??
        void close() {
            if(handle_!=INVALID_SOCKET){
                // The closesocket function closes an existing socket.
                closesocket(handle_);
                handle_=INVALID_SOCKET;
            }
        }

        ~TcpSocket(){ close();}

        // again to prevent copy and overwriting the class 
        TcpSocket(const TcpSocket&) = delete;
        TcpSocket& operator = (const TcpSocket&) = delete;

        // this thing if other socket is passed to this socket then close the other socket by copying the handle_
        TcpSocket(TcpSocket&& other) noexcept : handle_(other.handle_) {other.handle_ = INVALID_SOCKET;}
        TcpSocket& operator = (TcpSocket&& other) noexcept {if(this!=&other){close();handle_ = other.handle_ ; other.handle_=INVALID_SOCKET;} return *this;}

        void create(){
            close();
            // socket() creates socket which has parameter adress family , type of socket , protocol to use
            handle_ = socket(AF_INET , SOCK_STREAM , IPPROTO_TCP);
            if(handle_ == INVALID_SOCKET){
                throw std::runtime_error("listen() failed: " + std::to_string(WSAGetLastError()));
            }
        }

        void bindAndListen(const std::string& ip , int port , int backlog = 10){
            sockaddr_in addr{} ; 
            addr.sin_family = AF_INET;
            // The InetPton function converts an IPv4 or IPv6 Internet network address in its standard text
            InetPtonW(AF_INET ,conv.from_bytes(ip).c_str() ,&addr.sin_addr.s_addr);

            // htons just store the port in the big endian required by the network standard which otherwise by default is stored as little endian in memory
            addr.sin_port = htons(static_cast<u_short>(port));

            // The bind function associates a local address with a socket. and if no error occurs it return 0

            if(bind(handle_,reinterpret_cast<SOCKADDR*>(&addr) , sizeof(addr))==SOCKET_ERROR){
                throw std::runtime_error("bind() failed: " + std::to_string(WSAGetLastError()));
            }

            //The listen function places a socket in a state in which it is listening for an incoming connection. here backlog is The maximum length of the queue of pending connections it also returns 0 on sucess

            if (listen(handle_, backlog) == SOCKET_ERROR) throw std::runtime_error("listen() failed: " + std::to_string(WSAGetLastError()));
        }

        TcpSocket accept() const {

            // The accept function permits an incoming connection attempt on a socket

            SOCKET client = ::accept(handle_, nullptr, nullptr);
            if (client == INVALID_SOCKET) {
                throw std::runtime_error("accept() failed: " + std::to_string(WSAGetLastError()));
            }
            return TcpSocket(client);
        }

        TcpSocket connectTo(const std::string& ip , int port){
            sockaddr_in addr{};
            addr.sin_family=AF_INET;
            InetPtonW(AF_INET , conv.from_bytes(ip).c_str() , &addr.sin_addr.s_addr);
            addr.sin_port = htons(static_cast<u_short>(port));

            // The connect function establishes a connection to a specified socket.

            if(connect(handle_ , reinterpret_cast<SOCKADDR*>(&addr) , sizeof(addr))==SOCKET_ERROR){
                throw std::runtime_error("connect() failed: " + std::to_string(WSAGetLastError()));
            }
        }

        int sendAll(const char* data , int length){
            int total =0;
            while(total<length){

                // The send function sends data on a connected socket.

                int sent = send(handle_ , data+total , length-total , 0);
                if(sent<=0){
                    return sent;
                }
                total+=sent;
            }
            return total;
        }

        int recvSome(char* buffer , int length){

            // The recv function receives data from a connected socket or a bound connectionless socket.
            return recv(handle_ , buffer , length , 0);
        }

    };
}