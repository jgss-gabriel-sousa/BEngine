#include "Engine.h"
#include "DEFINITIONS.h"
#include <cstdlib>
#include <exception>
#include <iostream>
#ifdef _WIN32
#define _WIN32_WINNT 0x0500
#include <windows.h>
#endif

int main(){
#ifdef _WIN32
    if(SHOW_CONSOLE == 0){
        ShowWindow(GetConsoleWindow(), SW_HIDE);
    }
#endif

    try{
        Engine();
    }
    catch(const std::exception& e){
        std::cout<<"An Exception as occurred: ";
        std::cout << e.what() << std::endl;
        LogWrite();
        return EXIT_FAILURE;
    }

    LogWrite();
    return EXIT_SUCCESS;
}
