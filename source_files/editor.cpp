#include "headers/editor.hpp"

std::vector<std::pair<std::string, std::string>> Editor::getProjects() {
    return projects;
}

void Editor::removeProject(std::string proj) {
    auto it = std::find_if(projects.begin(), projects.end(), [proj](std::pair<std::string, std::string> p) {
        return p.first == proj;
    });
    if (it != projects.end()) {
        projects.erase(it);
    }
}

void Editor::removeProject(int proj) {
    projects.erase(projects.begin() + proj);
}


void Editor::createProject(std::string proj) {
    projects.push_back(std::make_pair(proj, ""));
}