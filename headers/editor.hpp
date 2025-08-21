#ifndef EDITOR_HPP
#define EDITOR_HPP

#include <vector>
#include <string>
#include <utility>
#include <algorithm>

class Editor {
    private:
        std::vector<std::pair<std::string, std::string>> projects;
    public:
        std::vector<std::pair<std::string, std::string>> getProjects();
        void removeProject(std::string proj);
        void removeProject(int proj);
        void createProject(std::string proj);
};

#endif