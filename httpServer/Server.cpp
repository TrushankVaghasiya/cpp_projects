#include <iostream>
#include <filesystem>
#include "server/HttpServer.hpp"

// this header replaces rarely used api from the windows.h to reduce compilation time and reduce excutable size
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

int main(){
    try{
        // Maximum length of full path

        char exePathA[MAX_PATH]{};

        //Retrieves the fully qualified path for the file that contains the specified module. here our specified module is nullptr so it retrives the path of the executable of current process and path is written in exePathA

        GetModuleFileNameA(nullptr , exePathA , MAX_PATH);
        std::filesystem::path exeDir = std::filesystem::path(exePathA).parent_path();
        std::filesystem::path candidate1 = exeDir / ".." / "web";
        std::filesystem::path candidate2 = exeDir / "web";

        // decides the real value of webroot . weakely_canoncial function converts the symbloic links(. or ..) into redundant elemnts
        
        std::string webroot = std::filesystem::exists(candidate1)?std::filesystem::weakly_canonical(candidate1).string():std::filesystem::exists(candidate2)?std::filesystem::weakly_canonical(candidate2).string():(std::filesystem::current_path()/"web").string();
        std:: cout << "Using webroot: " << webroot << std::endl;
        app::HttpServer server("127.0.0.1" , 5555 , webroot);
        server.start();
    }
    catch(const std::exception& ex){
        std::cerr<<"Fatal error:" <<ex.what() <<std::endl;
        return 1;
    }
    return 0;
}