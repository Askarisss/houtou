#include "Save_File.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Windows.h>

int GetDeathSaveFile(std::string variableNameSearched) {


    std::string path = GetPath();


    std::ifstream file(path); //Get File


    if (!file.is_open()) {
        std::cout << "[WARNING] Config is missing, loading default values.\n";
        return -1; // Game can continue without crashing!
    }


    //ReadEachLine
    std::string line;
    while (std::getline(file, line)) {
        size_t sep = line.find('=');
        if (sep != std::string::npos) {
            std::string key = line.substr(0, sep);
            std::string val = line.substr(sep + 1);
            if (key == "Player" && key == variableNameSearched) 
            {
                return std::stoi(val);
            }
            else if (key == "Enemy" && key == variableNameSearched) 
            {
                return std::stoi(val);
            } 
        }

    } 

    
    std::cout << "Variable name not fond in save file" << std::endl;
    return -1;
    
}



void IncrementDeathSaveNumber(std::string variableToIncrement) {

    std::string path = GetPath();

    std::ifstream file(path); //Get File


    if (!file.is_open()) {
        std::cout << "[WARNING] Config is missing, loading default values.\n";
        return; // Game can continue without crashing!
    }

    std::vector<std::string> lines;
    std::string line;

    int lineNumber = 0;

    int lineSelected = -1;
    std::string strLineSelected;

    std::string playerNumbDea;


    bool hasFoundVariable = false;


    while (std::getline(file, line)) {
        size_t sep = line.find('=');

            std::string key = line.substr(0, sep);
            std::string val = line.substr(sep + 1);
            if (key == variableToIncrement)
            {
                //numberOfPlayerDeath = std::stof(val);
                lineSelected = lineNumber;
                lines.push_back(line);
                lineNumber += 1;

                strLineSelected = key + "=";
                playerNumbDea = val;

                hasFoundVariable = true;


            }
            else
            {
                lines.push_back(line);
                lineNumber += 1;
            }
        

    }

    file.close();

    
    std::ofstream write_file;

    write_file.open(path);

    if (write_file.fail()) {

        std::cout << "erreur, impossible de réécrir le fichier" << std::endl;
        return;

    }


    for (int i = 0; i < lineNumber; i++) {

        if (i == lineSelected) {

            write_file << strLineSelected + std::to_string(std::stoi(playerNumbDea)+1) << std::endl;

        }

        else {

            write_file << lines[i] << std::endl;

        }

    }

    write_file.close();

    if (!hasFoundVariable) {

        std::cout << "Warning : Variable to increment for death has not been found" << std::endl;

    }
}



std::string GetPath() {

    std::vector<wchar_t> pathBuf; //Get Path
    DWORD copied = 0;
    do {
        pathBuf.resize(pathBuf.size() + MAX_PATH);
        copied = GetModuleFileName(0, &pathBuf.at(0), pathBuf.size());
    } while (copied >= pathBuf.size());

    pathBuf.resize(copied - 19);

    std::string path(pathBuf.begin(), pathBuf.end());

    path += "\\DeathFile.cfg";

    return path;

}