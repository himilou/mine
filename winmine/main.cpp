

#include "log.h"
#include <iostream>

using namespace std;

int main()
{
    char line [] = "hello world";
    char level [] = "INFO";
    cout << "hello world" << std::endl;
    cout <<  line << '[' << level << "] ";

    Log() << "boogie is a cat";
    Log("MESSAGE") << "it is cold outside";
    return 0;
}