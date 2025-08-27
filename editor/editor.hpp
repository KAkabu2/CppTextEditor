#ifndef EDITOR_HPP
#define EDITOR_HPP

#include <vector>
#include <string>
#include <utility>
#include <algorithm>
#include <iostream>
#include <fstream>
#include "../window/window.hpp"

class Editor {
    private:
        std::vector<std::string> files;
    public:
        std::vector<std::string> getFiles();
        void removeFile(std::string filename);
        void removeFile(int index);
        void createFile(std::string filename);
        std::string openFile(std::string filename);
        void saveFile(std::string filename);
        void closeFile(std::string filename);
};

#endif