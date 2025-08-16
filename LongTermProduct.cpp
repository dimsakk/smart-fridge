#include "LongTermProduct.h"
#include <iostream>
#include <string>
using namespace std;

LongTermProduct::LongTermProduct() :Product() {
	opened=false;
	LifespanOpened=0;
	DateOpened = "";
}

LongTermProduct::LongTermProduct(string d, double w, string e,bool o,int l,string d2) : Product(d, w, e) {
	opened=o;
	LifespanOpened=l;
	DateOpened=d2;
}

void LongTermProduct::print() {
	cout << "Long term product: " << endl;
	Product::print();
	opened ? cout << "Product has been opened at " << DateOpened << " and is edible for " << LifespanOpened << " days after opening" << endl : cout << "Product has not been opened and is edible for " << LifespanOpened << " days after opening" << endl;
}

string LongTermProduct::getdata() {
	string s1 = "Long term product: \n" + Product::getdata();
	if (opened) {
		s1 = s1 + "Product has been opened at " + DateOpened + " and is edible for " + to_string(LifespanOpened) + " days after opening\n";
		return s1;
	}
	else {
		s1 = s1 + "Product has not been opened and is edible for " + to_string(LifespanOpened) + " days after opening\n";
		return s1;
	}
	
}

bool LongTermProduct::isExpiring(string d) {
	string d1;
	string dateOPN = DateOpened;
	d1 = Product::Increment(d);
	d1 = Product::Increment(d1);
	
	bool b1=Product::compareDate(d1, Product::getexpirationDate()); //compare todays date incremented by two with normal expiration date
	bool b2 = false;
	if (opened){
		for (int i = 0; i < LifespanOpened;i++) {

			dateOPN=Product::Increment(dateOPN);//dateOPN is product expiration date incremented lifespanOpened times
		}
		b2 = Product::compareDate(d1, dateOPN); //compare todays date incremented by two with product expiration date incremented above
	}
	if (b1 || b2) //if either of each is expired return true
		return true;
	else
		return false;
}
