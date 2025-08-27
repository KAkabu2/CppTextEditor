#include "editor.hpp"

std::vector<std::string> Editor::getFiles() {
    return files;
}

void Editor::removeFile(std::string filename) {
    auto it = std::find(files.begin(), files.end(), filename);
    if (it != files.end()) {
        files.erase(it);
    }
}

void Editor::removeFile(int index) {
    if (index >= 0 && index < files.size()) {
        files.erase(files.begin() + index);
    }
    
}

std::string Editor::openFile(std::string filename) {
    std::cout << "Opening file: " << filename << std::endl;
    std::ifstream inFile(filename); 
    if (inFile.is_open()) {
        std::string content((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
        inFile.close();
        return content;
    } else {
        std::cout << "Failed to open file." << std::endl;
        return "";
    }
}

void Editor::saveFile(std::string filename) {
    // Implementation for saving a file
    std::cout << "Saving file: " << filename << std::endl;
    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        outFile << "File content goes here";
        outFile.close();
        std::cout << "File saved successfully." << std::endl;
    } else {
        std::cout << "Failed to save file." << std::endl;
    }
}

void Editor::createFile(std::string filename) {
    files.push_back(filename);
}