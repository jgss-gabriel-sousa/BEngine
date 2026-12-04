#include "Log.h"
#include <cstddef>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>

std::vector<std::string> vectorLog;

void LogPush(std::string text){
    std::cout<<text<<std::endl;
    vectorLog.push_back(text);
}

void LogWrite(){
    std::ofstream file;

    file.open("log.txt");
    for(std::size_t i = 0; i < vectorLog.size(); ++i){
        file<<vectorLog[i]<<std::endl;
    }
    file.close();
}
