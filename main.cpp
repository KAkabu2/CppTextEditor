#include "editor/editor.hpp"
#include "window/window.hpp"

int main() {
    Editor editor = Editor();
    while (true) {
        Window window = Window();
        if (!window.processMessages()) {
            break;
        }
    }
    // editor.openFile("file.txt");
    // editor.saveFile("file.txt");
    // editor.closeFile("file.txt");
    return 0;
}