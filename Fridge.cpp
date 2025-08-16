#include "Fridge.h"
#include <iostream>
#include <string>
#include <fstream>
using namespace std;



Fridge::Fridge(){
	NoOfItems = 0;
	LongTermCount = 0;
}
void Fridge::addShort(ShortTermProduct *product){
	if (NoOfItems < 10) { //can only accept up to 10 products
		pr[NoOfItems] = product;	//add to list, increase counter
		NoOfItems++;
	}
	else{
		cout <<"Error, fridge is full!\n\nAny key + Enter to continue\n"<<endl;
		char cont;
		cin>>cont;	
	}

}
void Fridge::addLong(LongTermProduct* product) {
	fstream outdata;
	if (LongTermCount == 0) { //flush file at first iteration
		string filepath = "LG.txt";

		outdata.open("LG.txt", std::ifstream::out | std::ifstream::trunc);
		if (!outdata.is_open() || outdata.fail())
		{
			outdata.close();
			printf("\nError : Failed to erase file content !");
		}
		outdata.close();
	}
	
	if (NoOfItems < 10) {//up to 10 products
		pr[NoOfItems] = product; //add to list, increase counters
		NoOfItems++;
		LongTermCount++;

		outdata.open("LG.txt", std::fstream::out|std::fstream::app); // opens the file
		if (!outdata) { // file couldn't be opened
			cerr << "Error: file could not be opened" << endl;
			exit(1);
		}
		outdata << pr[NoOfItems - 1]->getdata() << endl; //write the getdata() string into file
		outdata.close();
	}
	else{
		cout << "Error, fridge is full!\n\nAny key + Enter to continue\n" << endl;
		char cont;
		cin>>cont;
	}

}


void Fridge::print(){
	cout<<"All products inside:\n\n";
	for(int i=0;i<NoOfItems;i++){
		pr[i]->print();
		cout << endl;
	}
}
void Fridge::printExpiring(string d){
	cout << "The following products are expiring in the next 2 days or have already expired:\n\n";
	for (int i = 0; i < NoOfItems; i++) {
		if(pr[i]->isExpiring(d)){	//similar to print but checks isExpiring bool
			pr[i]->print();
			cout << endl;
		}
	}
}
void Fridge::readProduct(){
	char choice;
	cout<<"add long term or short term product(l/s)?\n";
	cin>>choice;
	
	string Tdescription;
	double Tweight;
	string TexpirationDate;
	
	cout<<"Insert product name: ";
	fflush(stdin);
	getline(cin,Tdescription);
	cout<<"\nInsert product weight (g): ";
	cin>>Tweight;
	cout<<"\nInsert expiration date (DD/MM/YYYY): ";
	cin>>TexpirationDate;
	
	
	
	if (choice == 'l' || choice == 'L'){ //here long term product
		int TLifespanOpened;
		string TDateOpened;
		
		cout<<"\nHow many days does the product last after opening?: ";
		cin>>TLifespanOpened;
		
		cout<<"\nHas the product been opened?(y/n)";
		cin>>choice;
		if (choice == 'y' || choice == 'Y'){ //here long term product has been opened
			cout<<"\nWhen was the product opened?(DD/MM/YYYY): ";
			cin>>TDateOpened;
			LongTermProduct *pTemp = new LongTermProduct(Tdescription,Tweight,TexpirationDate,true,TLifespanOpened,TDateOpened);
			this->addLong(pTemp);
		}else{ //here long term product has not been opened
			LongTermProduct *pTemp = new LongTermProduct(Tdescription,Tweight,TexpirationDate,false,TLifespanOpened,"");
			this->addLong(pTemp);
		}
			
	}else if (choice == 's' || choice == 'S'){ //here short term product
		ShortTermProduct *pTemp = new ShortTermProduct(Tdescription,Tweight,TexpirationDate);
		this->addShort(pTemp);
	}
}



