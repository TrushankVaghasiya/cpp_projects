/* main function of this file is to read the requested file by the client and it also returns the extension the requested file*/

#pragma once
#include <string>
#include <fstream>

namespace util{

    // inline keyword replace the fuction call at runtime with the fuction code to reduce over-head of function call

    inline std::string readFile(const std::string& path){
        std:: ifstream file(path , std::ios::binary);
        if(!file.is_open())return "";

        // first go to the end of the file to get the size of the file

        file.seekg(0 , std::ios::end);
        std::streamsize size=file.tellg();
        file.seekg(0, std::ios::beg);

        //  store the string in the buffer

        std::string content(static_cast<size_t>(size) , '\0');
        if(size>0){
            file.read(&content[0] , size);
            return content;
        }
    }

    // this function just returns the extension of the file
    inline std::string guessMime(const std::string& path){
        size_t dot = path.find_last_of('.');
        if(dot==std::string::npos){
            return "text/plain";
        }
        std::string ext = path.substr(dot+1);
        if(ext=="html" || ext=="htm") return "text/html";
        if(ext=="css") return "text/css";
        if(ext=="js") return "application/javascript"; 
        if(ext=="png") return  "image/png";
        if(ext=="gif") return "image/gif";
        return "text/plain";
    }
}