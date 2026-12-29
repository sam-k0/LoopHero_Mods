#pragma once

#include <string>
#include <direct.h>
#include <filesystem>
// File functions
namespace Filesys {

    inline std::string GetCurrentDir() // Returns EXE directory
    {
        char cCurrentPath[FILENAME_MAX]; // get working directory into buffer
        if (!_getcwd(cCurrentPath, sizeof(cCurrentPath)))
            exit(-1);
        cCurrentPath[sizeof(cCurrentPath) - 1] = '\0'; // not really required

        char* s = cCurrentPath; // save path from buffer into currentpath chararr
        std::string str(s);
        //free(s);
        return str;
    }

    // Returns the full path to this mod's asset dir, given the plugin name
    inline std::string GetAssetDir(const std::string& modId)
    {
        std::string assetDir = GetCurrentDir() + "\\Assets\\" + modId;
        std::error_code ec; // no exceptions
        std::filesystem::create_directories(assetDir, ec);
        return assetDir + "\\";
    }

    inline bool FileExists(const std::string& name) {
        if (FILE* file = fopen(name.c_str(), "r")) {
            fclose(file);
            return true;
        }
        else {
            return false;
        }
    }

}