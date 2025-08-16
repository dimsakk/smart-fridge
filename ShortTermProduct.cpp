#include "ShortTermProduct.h"
#include <iostream>
#include <string>
using namespace std;

ShortTermProduct::ShortTermProduct():Product(){
	
}

ShortTermProduct::ShortTermProduct(string d, double w, string e):Product(d,w,e){

}


void ShortTermProduct::print() {
	cout << "Short term product: " << endl;
	Product::print();
}

bool ShortTermProduct::isExpiring(string d) {
	d = Product::Increment(d);
	d = Product::Increment(d);//increment date by two and compare with expiration date
	return(Product::compareDate(d, Product::getexpirationDate()));
}
