#pragma once
#include <vector>
#include <thread>
#include <string>
#include <optional>
#include <Windows.h>
#include <filesystem>

#ifndef UTILS_H
#define UTILS_H

namespace utils
{
    const char* KeyNames[];
    bool IsKeyDown(DWORD VK);
    void KeyBinder(DWORD& target_key, int& BindID);

    namespace file
    {
        bool IsExistsFile(const std::string path);
        bool IsExistsDirectory(const std::string path);
        void SelectFilePath(std::string& vOut);
        void SelectDirectoryPath(const char* str, std::string& vOut);
        bool DoesFileExistInDirectory(const std::string path, const std::string file);
        std::string GetAppDataPath(const GUID id);
        std::vector<std::string> GetFileList(const std::string path, const std::string extension);
    }
}

#endif