#pragma once
#include <string>
#include "Bank.h"
using namespace std;
 
class FileManager
{
public:
    static void saveAll(const Bank &bank, const string &filename);
    static void loadAll(Bank &bank, const string &filename);
};