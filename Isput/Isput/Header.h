#pragma once
#include "Excep.h"
#include <vector>
#include <iostream>

using namespace std;
class Car {
	char brand[20];
	char model[20];
	char number[20];
	char vin[20];
public:
	//Constuctors
	Car() {
		strcpy_s(brand, 20, "none");
		strcpy_s(model, 20, "none");
		strcpy_s(vin, 20, "none");
		strcpy_s(number, 20, "none");
	}
	Car(const char* _brand) {
		if (sizeof(_brand) > 20)throw charBuf();
		strcpy_s(brand, 20, _brand);
		strcpy_s(model, 20, "none");
		strcpy_s(vin, 20, "none");
		strcpy_s(number, 20, "none");
	}
	Car(const char* _brand, const char* _model) {
		if (strlen(_brand) >= 20 || strlen(_model) >= 20) throw charBuf();
		strcpy_s(brand, 20, _brand);
		strcpy_s(model, 20, _model);
		strcpy_s(vin, 20, "none");
		strcpy_s(number, 20, "none");
	}

	Car(const char* _brand, const char* _model, const char* _vin) {
		if (strlen(_brand) >= 20 || strlen(_model) >= 20 || strlen(_vin) >= 20) throw charBuf();
		strcpy_s(brand, 20, _brand);
		strcpy_s(model, 20, _model);
		strcpy_s(vin, 20, _vin);
		strcpy_s(number, 20, "none");
	}

	Car(const char* _brand, const char* _model, const char* _vin, const char* _number) {
		if (strlen(_brand) >= 20 || strlen(_model) >= 20 || strlen(_vin) >= 20 || strlen(_number) >= 20) throw charBuf();
		strcpy_s(brand, 20, _brand);
		strcpy_s(model, 20, _model);
		strcpy_s(vin, 20, _vin);
		strcpy_s(number, 20, _number);
	}

	//		GETTERS		//
	char* getBrand() {
		return brand;
	}
	char* getModel() {
		return model;
	}
	char* getVIN() {
		return vin;
	}
	char* getNumber() {
		return number;
	}
	//		SETTERS		//
	void setBrand(const char* text) {
		if (strlen(text) >= 20) throw charBuf();
		strcpy_s(brand, 20, text);
	}

	void setModel(const char* text) {
		if (strlen(text) >= 20) throw charBuf();
		strcpy_s(model, 20, text);
	}

	void setVIN(const char* text) {
		if (strlen(text) >= 20) throw charBuf();
		strcpy_s(vin, 20, text);
	}

	void setNumber(const char* text) {
		if (strlen(text) >= 20) throw charBuf();
		strcpy_s(number, 20, text);
	}

	void Show() {						//SHOW CARS PARAMETRS
		cout << "Brand: " << brand << "\nModel: " << model << "\n VIN: " << vin << "\nNumber: " << number<<"\n";
	}
};
class Name {
protected:
	char fName[20];
	char sName[20];
	char patronymic[20];
public:
	Name() {
		strcpy_s(fName, 20, "none");
		strcpy_s(sName, 20, "none");
		strcpy_s(patronymic, 20, "none");
	}

	Name(const char* _fName) {
		if (strlen(_fName) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, "none");
		strcpy_s(patronymic, 20, "none");
	}

	Name(const char* _fName, const char* _sName) {
		if (strlen(_fName) >= 20 || strlen(_sName) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, _sName);
		strcpy_s(patronymic, 20, "none");
	}

	Name(const char* _fName, const char* _sName, const char* _patronymic) {
		if (strlen(_fName) >= 20 || strlen(_sName) >= 20 || strlen(_patronymic) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, _sName);
		strcpy_s(patronymic, 20, _patronymic);
	}

};
class Client : Name {
protected:
	vector < Car > mas	;	//Vector use here!
public:
	Client() {
		strcpy_s(fName, 20, "none");
		strcpy_s(sName, 20, "none");
		strcpy_s(patronymic, 20, "none");
		mas.push_back(Car());
	}

	Client(const char* _fName) {
		if (strlen(_fName) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, "none");
		strcpy_s(patronymic, 20, "none");
		mas.push_back(Car());
	}

	Client(const char* _fName, const char* _sName) {
		if (strlen(_fName) >= 20 || strlen(_sName) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, _sName);
		strcpy_s(patronymic, 20, "none");
		mas.push_back(Car());
	}

	Client(const char* _fName, const char* _sName, const char* _patronymic) {
		if (strlen(_fName) >= 20 || strlen(_sName) >= 20 || strlen(_patronymic) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, _sName);
		strcpy_s(patronymic, 20, _patronymic);
		mas.push_back(Car());
	}

	Client(const char* _fName, const char* _sName, const char* _patronymic, Car _car) {
		if (strlen(_fName) >= 20 || strlen(_sName) >= 20 || strlen(_patronymic) >= 20) throw charBuf();
		strcpy_s(fName, 20, _fName);
		strcpy_s(sName, 20, _sName);
		strcpy_s(patronymic, 20, _patronymic);
		mas.push_back(_car);
	}

	void ShowName() {
		cout << "\n\nInformation Client\nFirst name: " << fName << "\nSecond Name: " << sName << "\nPatronymic: " << patronymic;
	}
	void ShowCar() {
		cout << "\n\nInformation Car\n";
		for (int i = 0; i < mas.size(); ++i) {
			cout<<i<<". ";
			mas[i].Show();
		}
	}
	char* getFName() {
		return fName;
	}
	char* getSName() {
		return sName;
	}
	char* getPatr() {
		return patronymic;
	}
	bool isEmpty() {
		if (strcmp(fName, "none") == 0 || strcmp(sName, "none") == 0 || strcmp(patronymic, "none") == 0) return true; 
		return false;
	}
	bool isCopy(Client* temp) {
		if (strcmp(temp->getFName(),fName) ==0 && strcmp(temp->getSName(), sName)==0) return true;
		else return false;
	}
	Car getCar(int num) {
		return mas[num];
	}
	vector<Car> getMasCar(){
		return mas;
	}
	void addCar(Car _car) {
		mas.push_back(_car);
	}
	void setCar(int num, Car _car) {
		mas[num] = _car;
	}
	void setsName(const char* temp) {
		if (strlen(temp) >= 20) throw charBuf();
		strcpy_s(sName, 20, temp);
	}

	void setfName(const char* temp) {
		if (strlen(temp) >= 20) throw charBuf();
		strcpy_s(fName, 20, temp);
	}

	void setPatr(const char* temp) {
		if (strlen(temp) >= 20) throw charBuf();
		strcpy_s(patronymic, 20, temp);
	}

	void clearMas() {
		mas.clear();
	}
	void deleteCar(Car _car) {
		auto itCar = find_if(mas.begin(), mas.end(), [&_car](Car& tempcar) {//Поиск авто по лямбда функции
			if (strcmp(_car.getBrand(), tempcar.getBrand()) == 0 && strcmp(_car.getModel(), tempcar.getModel()) == 0 && strcmp(_car.getVIN(), tempcar.getVIN()) == 0) {
				return true;
			}
			else {
				return false;
			}
			});
		mas.erase(itCar);
	}
};