#ifndef LONGTERMPRODUCT_H
#define LONGTERMPRODUCT_H
#include <iostream>
#include <string>
#include "Product.h"
using namespace std;

class LongTermProduct:public Product
{
	private:
		bool opened;
		int LifespanOpened;
		string DateOpened;
	public:
		LongTermProduct();
		LongTermProduct(string d, double w, string e,bool o,int l,string d2);
		virtual void print();
		virtual bool isExpiring(string d);

		virtual string getdata(); //Returns the Print function in string form (for file write)
};

#endif
