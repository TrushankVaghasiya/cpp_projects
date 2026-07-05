#pragma once
#include "../net/Winsock.hpp"
#include "../net/Tcpsocket.hpp"
#include "../http/HTTPTypes.hpp"
#include "../http/HTTPParser.hpp"
#include "../http/HttpResponseBuilder.hpp"
#include "../util/FileUtil.hpp"
#include <string>
#include <iostream>

namespace app{
    class HttpServer{
        private:
            std::string ip_;
            int port_;
            std::string webroot_;
            net::winSock winsock_;
            net::TcpSocket listener_;

        public:

            // constructor intialises the ip,port,webroot(DNS protection),also invokes winsock

            HttpServer(std::string ip , int port , std::string webroot):ip_(std::move(ip)) , port_(port) , webroot_(std::move(webroot)) ,winsock_() {}

            // this function starts the server and starts accepting the request

            void start(){
                listener_.create();
                listener_.bindAndListen(ip_,port_);
                std::cout << "server listening on " << ip_ << ":" << port_ << std::endl;
                for(;;){
                    try{
                        auto client = listener_.accept();
                        handleClient(std::move(client));
                    }
                    catch(const std::exception& ex){
                        std::cerr << "Accept/Handle error: " << ex.what() << std::endl;
                    }
                }
            }
        
        private:

            // this function recives the incoming request from the client and stores in buffer

            std::string readHttpRequest(net::TcpSocket& socket){
                std::string request; char buffer[1024]; int totalBytes=0;
                while(true){
                    int bytesReceived = socket.recvSome(buffer , sizeof(buffer)-1);
                    if(bytesReceived<=0)break;
                    buffer[bytesReceived]='\0';
                    request+=buffer;
                    totalBytes+=bytesReceived;
                    if(request.find("\r\n\r\n")!=std::string::npos)break;
                    if(totalBytes>8192)break;
                }
                return request;
            }

            // this fucntion handles the request that is it will send the output to the client

            void handleClient(net::TcpSocket client){
                auto raw = readHttpRequest(client);
                if(raw.empty())return;
                auto req=http::Parser::parseRequest(raw);
                http::Response res;
                if(req.method=="GET"){
                    serveStatic(req.path , res);
                }
                else{
                    res = http::ResponseBuilder::simple(405 , "Method not allowed" , "this method is not supported.");
                }
                auto out = http::ResponseBuilder::build(res);
                client.sendAll(out.c_str() ,static_cast<int>(out.size()));
            }

            // this function checks if the requestes file exist or not and if yes it buils the response

            void serveStatic(const std::string& requestPath , http::Response& res){
                std::string path = requestPath;
                if(path == "/" || path.empty()){
                    path = "/index.html";
                }
                if(path[0]=='/'){
                    path=path.substr(1);
                }

                // to avoid path traveral

                if(path.find("..")!=std::string::npos){
                    res = http::ResponseBuilder::simple(403 , "Forbidden" , "Access Denied");
                    return;
                }
                std::string fullpath = webroot_ + "/" + path;
                std::cout << "Resolving path" << requestPath << "->" << fullpath << std::endl;
                auto content = util::readFile(fullpath);
                if(content.empty()){
                    res = http::ResponseBuilder::simple(404 , "NOT FOUND" , "File Not found:"+requestPath+"(resolved" + fullpath + ")");
                    return;
                }
                res.statusCOde=200;
                res.statusText="OK";
                res.contenttype=util::guessMime(fullpath);
                res.body=std::move(content);
            }

    };
}