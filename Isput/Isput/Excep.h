#pragma once
#include "fstream"
#include <algorithm>
#include <iostream>

using namespace std;

class charBuf{
public:
    void ErrorBase() {   cout << "Error: Buffer is small."<<endl; }
};