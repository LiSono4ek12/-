#pragma once
#include "Header.h"
#include "Excep.h"
#include "Func.h"
#include "fstream"
#include <algorithm>
#include <iostream>

using namespace std;

void ShowAllClient(vector <Client> _catalog) {
	for (auto i : _catalog) { i.ShowName(); i.ShowCar(); }
}
Client SelectClient(vector <Client> _catalog, char* _sName, char* _fName) {
	if (sizeof(_sName) > 20 || sizeof(_fName) > 20) throw charBuf();
	for (int i = 0; i < _catalog.size(); ++i) {
		if (strcmp(_catalog[i].getFName(), _fName) == 0 && strcmp(_catalog[i].getSName(), _sName) == 0) return _catalog[i];
	}
	return Client();
}
int SelectIntClient(vector <Client> _catalog, char* _sName, char* _fName) {
	if (strlen(_sName) > 20 || strlen(_fName) > 20) throw charBuf();
	for (int i = 0; i < _catalog.size(); ++i) {
		if (strcmp(_catalog[i].getFName(), _fName) == 0 && strcmp(_catalog[i].getSName(), _sName) == 0) return i;
	}
	cout << "\nError Select int Client";
	return -1;
}
void saveRepair(char* temp, char* ClientName, char* time) {//Сохраняем документ в тхт файл
	if (strlen(ClientName) >= 20 || strlen(time) >= 20) {
		throw charBuf(); // Исключение, если длина строки слишком велика
	}
	char fileName[50];
	strcpy_s(fileName, "Repair_");
	strcat_s(fileName, ClientName);
	strcat_s(fileName, time);
	strcat_s(fileName, ".txt");
	ofstream fout;
	fout.open(fileName);
	fout << temp;
	fout.close();
	cout << "\nWrite succefull";
}
const char* RepairInOneChar(Client _client, Car _car, char* _Data, char* _Work, char* _mileage, char* _money) {//Текст документа в один чар
	if (strlen(_Data) >= 20 || strlen(_Work) >= 500 || strlen(_mileage) >= 20 || strlen(_money)>=20) {
		throw charBuf(); // Исключение, если длина строки слишком велика
	}
	char temp[1000];
	strcpy_s(temp, "\tDocument of repair car\nClient first name: ");
	strcat_s(temp, _client.getFName());
	strcat_s(temp, "\nClient second name: ");
	strcat_s(temp, _client.getSName());
	strcat_s(temp, "\nDate of works: ");
	strcat_s(temp, _Data);
	strcat_s(temp, "\nCar information\nBrand: ");
	strcat_s(temp, _car.getBrand());
	strcat_s(temp, "\nModel: ");
	strcat_s(temp, _car.getModel());
	strcat_s(temp, "\nNumber: ");
	strcat_s(temp, _car.getNumber());
	strcat_s(temp, "\nVIN number: ");
	strcat_s(temp, _car.getVIN());
	strcat_s(temp, "\nMileage car: ");
	strcat_s(temp, _mileage);
	strcat_s(temp, "\nText of works: ");
	strcat_s(temp, _Work);
	strcat_s(temp, "\nPrice: ");
	strcat_s(temp, _money);
	return temp;
}
string saveToString(vector<Client> mas) {//Сохраняем масив клиентов в одну строку
	try {
		string temp;
		vector<Car> tempCar;
		for (auto u : mas) {
			temp += " CLIENT ";
			temp += u.getFName();
			temp += " ";
			temp += u.getSName();
			temp += " ";
			temp += u.getPatr();
			tempCar = u.getMasCar();
			for (auto it = tempCar.begin(); it != tempCar.end(); ++it) {
				temp += " CAR ";
				temp += it->getBrand();
				temp += " ";
				temp += it->getModel();
				temp += " ";
				temp += it->getNumber();
				temp += " ";
				temp += it->getVIN();
			}
			temp += " END ";
		}
		return temp;
	}
	catch (bad_cast& x) { cout << x.what(); }
}
void saveMas(vector<Client> mas) {//Сохраняем масив коиентов в бинарном файле
	string str = saveToString(mas);
	ofstream fout;
	fout.open("data.dat", ios::binary | ios::out);
	fout.write(str.c_str(), str.size());//Стринг в чар для корректной работы
	fout.close();
	cout << "\nWrite succefull\n";
}
vector<Client> loadCatalogClient() {
	try{
	vector<Client> clients;
	string str;
	// Открываем файл
	ifstream fin("data.dat", ios::binary);
	if (!fin) {
		cout << "Error opening file!" << endl;
	}
	// Определяем размер файла
	fin.seekg(0, ios::end);
	size_t fileSize = fin.tellg();
	fin.seekg(0, ios::beg);
	// Считываем содержимое файла
	str.resize(fileSize);
	fin.read(&str[0], fileSize);
	fin.close();
	char* cstr = &str[0];  // str.c_str() возвращает const char*, поэтому используем &str[0]
	char* context = nullptr;
	char* token = strtok_s(&str[0], " ", &context);
	char temp[30];
	strcpy_s(temp, token);
	Client tempCl;
	Car tempCar;
	while (token != nullptr) {
		if (token != nullptr) {
			strcpy_s(temp, sizeof(temp), token);
			if (strcmp(temp, "CLIENT") == 0) {
				tempCl.clearMas();
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCl.setfName(temp);
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCl.setsName(temp);
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCl.setPatr(temp);
			}
			else if (strcmp(temp, "CAR") == 0) {
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCar.setBrand(temp);
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCar.setModel(temp);
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCar.setNumber(temp);
				token = strtok_s(nullptr, " ", &context);
				strcpy_s(temp, 20, token);
				tempCar.setVIN(temp);
				tempCl.addCar(tempCar);
			}
			else if (strcmp(temp, "END") == 0) {
				clients.push_back(tempCl);
			}
		}
		token = strtok_s(nullptr, " ", &context);
	}
	return clients;
	}
	catch (bad_cast& x) { cout << x.what(); }
}
void SearchCarBrand(Client tempClient, char* _brand) {
	if (strlen(_brand) >= 20) {
		throw charBuf(); // Исключение, если длина строки слишком велика
	}
	for (auto i : tempClient.getMasCar()) {
		if (strcmp(i.getBrand(), _brand) == 0) {
			i.Show();
		}
	}
}
void SearchCarNumber(Client tempClient, char* _temp) {
	for (auto i : tempClient.getMasCar()) {
		if (strcmp(i.getNumber(), _temp) == 0) {
			i.Show();
		}
	}
}