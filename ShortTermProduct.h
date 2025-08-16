#ifndef SHORTTERMPRODUCT_H
#define SHORTTERMPRODUCT_H
#include "Product.h"
using namespace std; 
class ShortTermProduct:public Product
{
	private:
		
	public:
		ShortTermProduct();
		ShortTermProduct(string d, double w, string e);
		virtual void print();
		virtual bool isExpiring(string d);
		//(here we dont need getdata as only long term products get saved into file)
};

#endif
