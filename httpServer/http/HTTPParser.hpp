#pragma once
#include "HTTPTypes.hpp"
#include <sstream>

namespace http{
    class Parser{
        public:
            static Request parseRequest(const std::string& raw){
                Request req;
                
                // converts the string to stream

                std::istringstream stream(raw);
                std::string line;

                // extracting the first 3 values of request as they are fixed

                if(std::getline(stream,line)){
                    std::istringstream l(line);
                    l>>req.method>>req.path>>req.version;
                }

                // from remaining request headers are extracted 

                while(std::getline(stream,line) && line!="\r" && !line.empty()){
                    size_t pos=line.find(':');
                    if(pos!=std::string::npos){
                        std::string key = line.substr(0,pos) , value = line.substr(pos+1);
                        while(!value.empty() && (value[0]==' ' || value[0] =='\r')){
                            value.erase(0,1);
                        }
                        req.headers[key]=value;
                    }
                }
                return req;
            }
    };
}