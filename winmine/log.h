#pragma once
#include <iostream>
#include <sstream>
#include <string>

#ifdef _WIN32
// Declared here so the engine doesn't have to include windows.h
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char*);
#endif

class Log
{
    public:
        explicit Log(const char* level = "INFO") { line << '[' << level << "] "; }

        ~Log()
        {
            line << '\n';
            const std::string text = line.str();
            std::cerr << text;
#ifdef _WIN32
            OutputDebugStringA(text.c_str());
#endif
        }

        template <typename T>
        Log& operator<<(const T& value) { line << value; return *this; }

    private:
        std::ostringstream line;
};