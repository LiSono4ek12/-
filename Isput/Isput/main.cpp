#pragma once
#include "Header.h"
#include "Func.h"
#include "Excep.h"
#include "fstream"
#include <algorithm>
#include <iostream>

using namespace std;

void main() {
	try {
		vector <Client> catClient;
		catClient = loadCatalogClient();
	int menuIn;
	bool menuCycle = true;
	while (menuCycle) {
		cout << "\nSelect the menu item\n1.Client\n2.Repair\n3.Car\n4.Save data\n0.Exit program"; cin >> menuIn;
		switch (menuIn) {
		case 1: {//Пункт роботы с клиентами
			cout << "\n\nSelect the menu item\n1.Show all Client\n2.Search client\n3.Add new client\n0. Exit to main menu"; cin >> menuIn;
			switch (menuIn) {
			case 1://Показать всех клиентов
				ShowAllClient(catClient);
				break;
			case 2:{//Поиск клиента
				try {
					bool clientMenuCycle = true;
					char secName[20];
					char firName[20];
					cout << "\nInput client Second Name: "; cin >> secName;
					cout << "\nInput client First Name: "; cin >> firName;
					Client temp = SelectClient(catClient, secName, firName);
					while (clientMenuCycle) {
						if (!temp.isEmpty()) {
							temp.ShowName();
							cout << "\n\nSelect the menu item\n1.Show car\n2.Add new car\n3.Delete car\n4.Delete client\n0. Exit to main menu"; cin >> menuIn;
						}
						else {
							cout << "\nClient not search";
							menuIn = 0;
						}
						switch (menuIn) {
						case 1://Показываем авто клиента
							temp.ShowCar();
							break;
						case 2: {//Добавляем авто клиенту
							char cBrand[20];
							char cModel[20];
							char cNumber[20];
							char cVIN[20];
							cout << "\nInput car Brand: "; cin >> cBrand;
							cout << "\nInput car Model: "; cin >> cModel;
							cout << "\nInput car Number: "; cin >> cNumber;
							cout << "\nInput car VIN: "; cin >> cVIN;
							Car tempCar(cBrand, cModel, cVIN, cNumber);
							tempCar.Show();
							int selectCorrectly;
							cout << "\nInformation is correct?\nSelect:\t1. Yes\t0. Exit"; cin >> selectCorrectly;
							if (selectCorrectly == 1) {
								catClient[SelectIntClient(catClient, temp.getSName(), temp.getFName())].addCar(tempCar);
								cout << "\nAdd succefull";
								temp = SelectClient(catClient, secName, firName);
							}
							else if (selectCorrectly == 0) {
								cout << "\nExiting....";
							}
							break; }
						case 3: {
							int numCar = 0;
							temp.ShowName();
							cout << "\n\nSelect the car number";
							temp.ShowCar();
							cin >> numCar;
							if (numCar <= temp.getMasCar().size() - 1) {
								catClient[SelectIntClient(catClient, temp.getSName(), temp.getFName())].deleteCar(temp.getCar(numCar));//у елемента каталога через метод класса удаляем машину
								cout << "\nDelete succefull";
							}
							else { cout << "\nInvalid input\nExiting...."; }
							break;
						}
						case 4: {
							auto it = find_if(catClient.begin(), catClient.end(), [&temp](Client& client) {//Поиск клиента через лямбда функцию
								if (strcmp(temp.getFName(), client.getFName()) == 0 && strcmp(temp.getSName(), client.getSName()) == 0) return true;
								else return false;
								});
							catClient.erase(it);//удаляем клиента
							cout << "\nDelete client succefull\n";
							clientMenuCycle = false;
							break; }
						case 0:
							saveMas(catClient);
							clientMenuCycle = false;
							cout << "\nExiting....\n";
							break;
						default:
							cout << "\nInvalid input";
							break;
						}
					}
				}
				catch (charBuf& x) { x.ErrorBase(); }
				break; 
			}
			case 3:{//Добавление нового клиента
				char firName[20];
				char secName[20];
				char patr[20];
				char cBrand[20];
				char cModel[20];
				char cNumber[20];
				char cVIN[20];
				cout << "\nInput first name: "; cin >> firName;
				cout << "\nInput second name: "; cin >> secName;
				cout << "\nInput patronymic: "; cin >> patr;
				cout << "\nInput car Brand: "; cin >> cBrand;
				cout << "\nInput car Model: "; cin >> cModel;
				cout << "\nInput car Number: "; cin >> cNumber;
				cout << "\nInput car VIN: "; cin >> cVIN;
				int selectCorrectly;
				try {
					Client temp(firName, secName, patr, Car(cBrand, cModel, cVIN, cNumber));
					temp.ShowName();
					temp.ShowCar();
					cout << "\nInformation is correct?\nSelect:\t1. Yes\t0. Exit"; cin >> selectCorrectly;
					if (selectCorrectly == 1) {
						catClient.push_back(temp);
						saveMas(catClient);
					}
					else if (selectCorrectly == 0) {
						cout << "\nExiting....";
					}
				}
				catch (charBuf& x) { x.ErrorBase(); }
				break;
			}
			case 0: 
				saveMas(catClient);
				cout << "\nExiting....\n";
				break;
			default:
				cout << "\nInvalid input";
				break;
			}
			break;	
		}
		case 2: {
			try{//Создание документа об ремонте
			cout << "\nSearch client:";
			char secName[20];
			char firName[20];
			cout << "\nInput client Second Name: "; cin >> secName;
			cout << "\nInput client First Name: "; cin >> firName;
			Client temp = SelectClient(catClient, secName, firName);
			if (temp.isEmpty()) {//Проверка найден ли клиент
				cout << "\nClient not search";
				menuIn = 0;
			}
			else {
				int numCar = 0;
				temp.ShowName();
				cout << "\n\nSelect the car number";
				temp.ShowCar();
				cin >> numCar;
				if(numCar<= temp.getMasCar().size() - 1){//Проверка на ввод корректного номера авто
					char dateWork[20];
					cout << "\nInput date works(day.month.year) - "; cin >> dateWork;
					char mileageCar[20];
					cout << "\nInput Mileage car - "; cin >> mileageCar;
					char textWork[500];
					cout << "\nInput text of work(max 500 symbol)"; 
					cin.ignore(20000, '\n');
					cin.getline(textWork, 500);
					cin.ignore(200000,'\n');
					char money[20];
					cout << "\nInput price: "; cin >> money;
					char textForFile[1000]; 
					strcpy_s(textForFile, RepairInOneChar(temp, temp.getCar(numCar), dateWork, textWork, mileageCar, money));
					int selectCorrectly;
					cout << "\nInformation is correct?\n" << textForFile << "\nSelect:\t1. Yes\t0. Exit"; cin >> selectCorrectly;
					if(selectCorrectly == 1){
						saveRepair(textForFile, temp.getSName(), dateWork);
					}
					else if (selectCorrectly == 0) { 
						cout << "\nExiting....";
					}
					else { cout << "\nInvalid input\nExiting...."; }
				}
				else{ cout << "\nInvalid input\nExiting...."; }
			}
			}
			catch (charBuf& x) { x.ErrorBase(); }
			break;
		}
		case 3: {
			cout << "\nSelect the menu item\n1.Search for brand\n2.Search for number\n0.Exit program"; cin >> menuIn;
			switch (menuIn) {
			case 1: {
				try{
				char brand[20];
				cout << "\nInput brand: "; cin >> brand;
				for (auto i : catClient) {
					SearchCarBrand(i, brand);
				}
				}
				catch(charBuf& x) {
					x.ErrorBase();
				}
				break;
				}
			case 2: {
				try {
					char number[20];
					cout << "\nInput number: "; cin >> number;
					for (auto i : catClient) {
						SearchCarNumber(i, number);
					}
				}
				catch (charBuf& x) {
					x.ErrorBase();
				}
				break;
				}
			case 0:
				cout << "\nExiting....\n";
				break;
			default:
				cout << "\nInvalid input";
				break;
			}
			break;
		}
		case 4: {
			saveMas(catClient);
			break;
		}
		case 0:
			saveMas(catClient);
			cout << "\nExiting....\n";
			menuCycle = false;
			break;
		default:
			cout << "\nInvalid input";
			break;
		}
	}
	cin.get();
	cin.get();
	}
	catch (const bad_cast& x) { cout << x.what(); }
}