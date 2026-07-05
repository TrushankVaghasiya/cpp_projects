#pragma once
#include "./net/Winsock.hpp"
#include "./net/TcpSocket.hpp"
#include <string>

namespace app{
    class Httpclient{
        private:
            net::winSock winsock_;
            net::TcpSocket socket_;
        public:
            Httpclient():winsock_(){socket_.create();};
            std::string get(const std::string& host , int port,const std::string& path){
                socket_.connectTo(host,port);
                std::string req = "GET" + path + " HTTP/1.1\r\nHost: " + host + ":" +std::to_string(port)+"\r\nConnection: close\r\n\r\n";
                socket_.sendAll(req.c_str() , static_cast<int>(req.size()));
                std::string resp;   
                char buf[1024];
                int n;
                while((n=socket_.recvSome(buf , sizeof(buf)))>0){
                    resp.append(buf , buf+n);
                }
                return resp;
            }
    };
}