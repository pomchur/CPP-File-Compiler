#include <iostream>
#include <algorithm>
#include <cstdlib>
#include <string>

std::string filename;
std::string programName;

void input(std::string& var, std::string tip) {
    std::cout << "Input " << tip << " : ";
    std::getline(std::cin, var);
    std::cout << std::endl;
}

void compileFiles(std::string operatingSystem) {
    std::string otherfiles;
    std::string includeDirectories;
    std::string linkLibraries;


    if (operatingSystem == "LINUX") {
        bool includeGraphics = false;
        std::string answer;

        std::string windowsOtherFiles;
        std::string windowsIncludeDirectories;
        std::string windowsLinkLibraries;

        std::cout << "Include Graphics? (true or false) : ";
        std::getline(std::cin, answer);
        if (answer == "true" || answer =="t") {
            includeGraphics = true;
        } else if (answer == "false" || answer =="f") {
            includeGraphics = false;
        }

        if (includeGraphics == true) {
            otherfiles = " imguilib.a";
            includeDirectories = " -Iimgui -Iimgui/backends";
            linkLibraries = " -lglfw -lGLEW -lGL -ldl -lpthread";

            windowsOtherFiles = " imguilib_windows.a";
            windowsIncludeDirectories = " -Iimgui -Iimgui/backends -DGLEW_STATIC";
            windowsLinkLibraries = " -lglew32 -lglfw3 -lopengl32 -lgdi32";
        } else if (includeGraphics == false) {
            otherfiles = "";
            includeDirectories = "";
            linkLibraries = "";

            windowsOtherFiles = "";
            windowsIncludeDirectories = "";
            windowsLinkLibraries = "";
        }

        input(filename, "File Name");
        input(programName, "Program Name");

        std::string linuxCommand = "g++ " + filename + otherfiles + includeDirectories + linkLibraries + " -o " + programName;
        std::string windowsCommand = "x86_64-w64-mingw32-g++ " + filename + windowsOtherFiles + windowsIncludeDirectories + windowsLinkLibraries + " -static -o " + programName + ".exe";

        std::cout << "Building Linux Version...\n";
        int runLinux = std::system(linuxCommand.c_str());

        std::cout << "Building Windows Version...\n";
        int runWindows = std::system(windowsCommand.c_str());
    } else if (operatingSystem == "WINDOWS") {
        bool includeGraphics = false;
        std::string answer;

        std::string windowsOtherFiles;
        std::string windowsIncludeDirectories;
        std::string windowsLinkLibraries;

        std::cout << "Include Graphics? (true or false) : ";
        std::cin >> answer;
        std::cout << std::endl;
        if (answer == "true" || answer =="t") {
            includeGraphics = true;
        } else if (answer == "false" || answer =="f") {
            includeGraphics = false;
        }

        if (includeGraphics == true) {
            windowsOtherFiles = " imguilib_windows.a";
            windowsIncludeDirectories = " -Iimgui -Iimgui/backends -DGLEW_STATIC";
            windowsLinkLibraries = " -lglew32 -lglfw3 -lopengl32 -lgdi32";
        } else if (includeGraphics == false) {
            windowsOtherFiles = "";
            windowsIncludeDirectories = "";
            windowsLinkLibraries = "";
        }

        input(filename, "File Name");
        input(programName, "Program Name");

        std::string command = "g++ " + filename + windowsOtherFiles + windowsIncludeDirectories + windowsLinkLibraries + " -static -o " + programName + " && " + programName + ".exe";

        int run = std::system(command.c_str());
    } else if (operatingSystem == "MACOS") {
        bool includeGraphics = false;
        std::string answer;

        std::cout << "Include Graphics? (true or false) : ";
        std::cin >> answer;
        std::cout << std::endl;
        if (answer == "true" || answer =="t") {
            includeGraphics = true;
        } else if (answer == "false" || answer =="f") {
            includeGraphics = false;
        }

        if (includeGraphics == true) {
            otherfiles = " imguilib.a";
            includeDirectories = " -Iimgui -Iimgui/backends -I/opt/homebrew/include -I/usr/local/include";
            linkLibraries = " -L/opt/homebrew/lib -L/usr/local/lib -lglfw -lGLEW -framework OpenGL -framework Cocoa -framework IOKit -framework CoreVideo";
        } else if (includeGraphics == false) {
            otherfiles = "";
            includeDirectories = "";
            linkLibraries = "";
        }

        input(filename, "File Name");
        input(programName, "Program Name");

        std::string command = "g++ " + filename + otherfiles + includeDirectories + linkLibraries + " -o " + programName + " && " + "./" +programName;

        int run = std::system(command.c_str());
    }
}

int main() {
    #ifdef _WIN32
        compileFiles("WINDOWS");
    #elif defined(__linux__)
        compileFiles("LINUX");
    #elif defined(__APPLE__)
        compileFiles("MACOS");
    #endif

    return EXIT_SUCCESS;
}

