#pragma once
#include "Header.h"
#include "fstream"
#include <algorithm>
#include <iostream>

using namespace std;

void ShowAllClient(vector <Client> _catalog);
Client SelectClient(vector <Client> _catalog, char* _sName, char* _fName);
int SelectIntClient(vector <Client> _catalog, char* _sName, char* _fName);
void saveRepair(char* temp, char* ClientName, char* time);
const char* RepairInOneChar(Client _client, Car _car, char* _Data, char* _Work, char* _mileage, char* _money);
string saveToString(vector<Client> mas);
void saveMas(vector<Client> mas);
vector<Client> loadCatalogClient();
void SearchCarBrand(Client tempClient, char* _brand);
void SearchCarNumber(Client tempClient, char* _temp);