#include "Save_File.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <Windows.h>

void ManageSaveFile() {


    std::string path = GetPath();



    std::ifstream file(path); //Get File


    if (!file.is_open()) {
        std::cout << "[WARNING] Config is missing, loading default values.\n";
        return; // Game can continue without crashing!
    }

    else {

        std::cout << "fichier ouvert avec succès" << std::endl;

    }


    //ReadEachLine
    std::string line;
    while (std::getline(file, line)) {
        size_t sep = line.find('=');
        if (sep != std::string::npos) {
            std::string key = line.substr(0, sep);
            std::string val = line.substr(sep + 1);
            if (key == "Player") 
            {
                //numberOfPlayerDeath = std::stof(val);
                std::cout << "mort du joueur : " << val << std::endl;

            }
            else if (key == "Enemy") 
            {
                //numberOfEnemyDeath = std::stoi(val);
                std::cout << "mort de l'enemi : " << val << std::endl;
            } 
        }

    }  

    
}



void PlayerDied() {

    std::string path = GetPath();

    std::ifstream file(path); //Get File


    if (!file.is_open()) {
        std::cout << "[WARNING] Config is missing, loading default values.\n";
        return; // Game can continue without crashing!
    }

    else {

        std::cout << "fichier ouvert avec succès" << std::endl;

    }

    std::vector<std::string> lines;
    std::string line;

    int lineNumber = 0;

    int lineSelected;
    std::string strLineSelected;

    std::string playerNumbDea;


    while (std::getline(file, line)) {
        size_t sep = line.find('=');

            std::string key = line.substr(0, sep);
            std::string val = line.substr(sep + 1);
            if (key == "Player")
            {
                //numberOfPlayerDeath = std::stof(val);
                std::cout << "mort du joueur : " << val << std::endl;
                lineSelected = lineNumber;
                lines.push_back(line);
                lineNumber += 1;

                strLineSelected = key + "=";
                playerNumbDea = val;


            }
            else
            {
                std::cout << "not player" << std::endl;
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

    else {

        std::cout << "c'est tout good on peut reecrir" << std::endl;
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


}


void EnemyDied() {

    std::string path = GetPath();

    std::ifstream file(path); //Get File


    if (!file.is_open()) {
        std::cout << "[WARNING] Config is missing, loading default values.\n";
        return; // Game can continue without crashing!
    }

    else {

        std::cout << "fichier ouvert avec succès" << std::endl;

    }

    std::vector<std::string> lines;
    std::string line;

    int lineNumber = 0;

    int lineSelected;
    std::string strLineSelected;

    std::string playerNumbDea;


    while (std::getline(file, line)) {
        size_t sep = line.find('=');

        std::string key = line.substr(0, sep);
        std::string val = line.substr(sep + 1);
        if (key == "Enemy")
        {
            //numberOfPlayerDeath = std::stof(val);
            std::cout << "mort du joueur : " << val << std::endl;
            lineSelected = lineNumber;
            lines.push_back(line);
            lineNumber += 1;

            strLineSelected = key + "=";
            playerNumbDea = val;


        }
        else
        {
            std::cout << "not player" << std::endl;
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

    else {

        std::cout << "c'est tout good on peut reecrir" << std::endl;
    }

    for (int i = 0; i < lineNumber; i++) {

        if (i == lineSelected) {

            write_file << strLineSelected + std::to_string(std::stoi(playerNumbDea) + 1) << std::endl;

        }

        else {

            write_file << lines[i] << std::endl;

        }

    }

    write_file.close();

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

    std::cout << path;

    return path;

}