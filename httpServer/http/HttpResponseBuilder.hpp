#pragma once
#include "HTTPTypes.hpp"
#include <sstream>

namespace http{
    class ResponseBuilder{
        public:
            static std::string build(const Response& res){
                std::ostringstream response;
                response << "HTTP/1.1" << res.statusCOde << " " << res.statusText << "\r\n";
                response << "Content-Type: " << res.contenttype << " " << "\r\n";
                response << "Content-Length: " << res.body.size() << "\r\n";
                response << "Connection-close\r\n\r\n";
                response << res.body;
                return response.str();
            }
            static Response simple( int code,const std::string& text ,const std::string& message){
                Response r;
                r.statusCOde=code;
                r.statusText=text;
                r.contenttype="text/html";
                r.body="<html><body><h1>"+std::to_string(code)+ " " + text+ "</h1><p>" + message + "</p></body></html>";
            }
    };
}