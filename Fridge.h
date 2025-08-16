#ifndef FRIDGE_H
#define FRIDGE_H
#include "Product.h"
#include "LongTermProduct.h"
#include "ShortTermProduct.h"
#include <iostream>
#include <string>
using namespace std;

class Fridge
{
	private:
		Product *pr[10];
		int NoOfItems;
		int LongTermCount; //counter to flush file on first iteration 
	public:
		Fridge();
		void addShort(ShortTermProduct *product);
		void addLong(LongTermProduct *product);
		void readProduct();
		void print();
		void printExpiring(string d);

};

#endif
