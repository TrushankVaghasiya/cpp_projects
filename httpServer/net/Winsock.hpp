/* main purpose of this winSock class is to intialise the winsock.dll as it contains all the apis required for the software to communicate through network it also cleansup once the connection broken*/

#pragma once
#include <winsock2.h>
#include <WS2tcpip.h>
#include <stdexcept>
#include <string>

namespace net{
    class winSock{
        public:
            winSock(){

                // here version is the most widely supported modern version on windows

                WORD version = MAKEWORD(2,2); 

                /*WORD is a typedef to represent usigned 16 byte integr and MAKEWORD function just concatenate the two integers in their binary form to return an integer*/


                //WSADATA structure contains information about the Windows Sockets implementation
                WSADATA wsaData{};


                // WSAStartup function initiates use of the Winsock DLL by a process
                // A pointer to the WSADATA data structure that is to receive details of the Windows Sockets implementation 
                int result = WSAStartup(version , &wsaData);

                // WSAStartup function intialises the winsock.dll and returns 0 on success 

                if(result!=0){
                    throw std :: runtime_error("WSAStartup failed :" + std::to_string(result));
                }

            }

            ~winSock() {WSACleanup();} // WSACleanup the intialised winsock.dll     


            // this part is mainly to avoid copy and overwriting of the same socket though i did not understand the syntax of this ???
            winSock(const winSock&) = delete;
            winSock& operator = (const winSock&) = delete;

    };
}