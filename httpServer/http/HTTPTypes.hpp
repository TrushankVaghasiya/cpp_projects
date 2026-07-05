#pragma once
#include <string>
#include <map>

namespace http{
    struct Request{
        std::string method,path,version;
        std::map<std::string,std::string> headers;
        std::string body;
    };

    struct Response{
        int statusCOde{200};
        std::string statusText{"OK"};
        std::string contenttype{"Text/plain"};
        std::string body;
    };

}