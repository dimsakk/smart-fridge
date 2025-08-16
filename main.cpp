#include <iostream>
#include "ShortTermProduct.h"
#include "LongTermProduct.h"
#include "Fridge.h"
#include <string>
#include <sstream>
#include <fstream>
using namespace std;

void blank(int d); //to make output pretty :)
void logo();
void viewfridge(Fridge LG,string d);// prints long products from file, then all products, then products that have/are about to expire

int main(int argc, char** argv) {
	//22/12/2022 Is a good date to test for expired products
	ShortTermProduct p1("Forgotten-meatloaf",100,"13/09/2014");
	ShortTermProduct p2("Carrot",50, "28/12/2022");
	ShortTermProduct p3("Butter",250,"24/12/2022");
	ShortTermProduct p4("Peanuts",150, "07/02/2077");
	LongTermProduct p5("Natural Juice",1000,"01/01/2023",false,6,"");
	LongTermProduct p6("Canned soup", 300, "01/03/2023", true, 3, "19/12/2022");
	LongTermProduct p7("Canned soup", 300, "01/03/2023", false, 3, "");
	LongTermProduct p8("Milk", 1000, "23/12/2022", false, 5, "");
	LongTermProduct p9("Yogurt", 200, "29/12/2022", true, 3, "22/12/2022");
	LongTermProduct p10("Fanta", 1000, "04/05/2024", true, 365, "20/12/2022");
	Fridge LG;
	LG.addShort(&p1);
	LG.addShort(&p2);
	LG.addShort(&p3);
	LG.addShort(&p4);
	LG.addLong(&p5);
	LG.addLong(&p6);
	LG.addLong(&p7);
	LG.addLong(&p8);
	LG.addLong(&p9);
	LG.addLong(&p10);
	

	string d;
	int i1, i2, i3;
	do{
		stringstream s1,s2,s3;
		blank(70);
		logo();
		cout<<"Date Setup: (DD/MM/YYYY)";
		blank(5);
		cin>>d;
		s1<<d.substr(0,2);
		s1>>i1;
		s2<<d.substr(3,2);
		s2>>i2;
		s3<<d.substr(6,4);
		s3>>i3;
		if(d.substr(2,1)!="/"||d.substr(5,1)!="/"){ //check for valid date
			i1=0;
		}
	}while(i1==0||i2==0||i3==0||i1>31||i2>12); //check for valid date numbers
	
	
	bool finished = false;
	int choice;
	
	
	
	do{
		blank(70);
		cout<<"              MENU\n\n\n1)View Fridge      2)Add Product\n\n3)Exit\n\n\n\n";
		cin>>choice;
		switch (choice){
			case 1:
				blank(50);
				viewfridge(LG,d);
				break;
			case 2:
				blank(50);
				LG.readProduct();
				break;
			case 3:
				finished = true;
				break;
				blank(50);
			default:
				cout<<"       Invalid choice!\n\nAny key + Enter to continue\n";
				cin>>choice;
		}
	}while(!finished);
	blank(50);
	logo();


 








	return 0;
}
void logo(){
	string logo = "\n _      _____     _      _  __     _         _____                 _ \n| |    / ____|   | |    (_)/ _|   ( )       / ____|               | |\n| |   | |  __    | |     _| |_ ___|/ ___   | |  __  ___   ___   __| |\n| |   | | |_ |   | |    | |  _/ _ \\ / __|  | | |_ |/ _ \\ / _ \\ / _` |\n| |___| |__| |   | |____| | ||  __/ \\__ \\  | |__| | (_) | (_) | (_| |\n|______\\_____|   |______|_|_| \\___| |___/   \\_____|\\___/ \\___/ \\__,_|\n";
	cout<<logo<<endl;
}
void blank(int d) {
	for (int i = 0; i < d; i++) {
		cout << endl;
	}
}
void viewfridge(Fridge LG,string d){
	cout << "Long term products stored in text file:\n\n";
	fstream file;
	file.open("LG.txt", ios::in);
	if(!file)
		cout<<"No such file!";
	string s;
	while (getline(file, s)) {
		cout << s << "\n";	//print contents line by line
	}
	file.close();
	cout << "\n\nAny key + Enter to continue\n";

	char cont; //continue character used only to wait between screens
	cin >> cont;
	blank(70);
	LG.print(); //Print all contents
	cout << "\n\nAny key + Enter to continue\n";

	cin >> cont;
	blank(70);
	LG.printExpiring(d); //Print all expiring Products
	cout << "\n\nAny key + Enter to continue\n";

	cin >> cont;
	blank(50);
}








