#ifndef PRODUCT_H
#define PRODUCT_H
#include <iostream>
#include <string>
using namespace std;

class Product
{
    private:
        string description;
        double weight;
        string expirationDate;

    public:
        Product();
        Product(string d, double w, string e);
        virtual void print();
        virtual bool isExpiring(string d) = 0;
        virtual string getdata(); //Returns the Print function in string form (for file write)

        bool leapYear(int year); //returns true if current year is leap year (for endOfMonth)
        bool endOfMonth(int month, int day, int year); //returns true if current date is end of month (for increment)
        string Increment(string d);//increments the date by 1 day and returns (for isExpiring)
        bool compareDate(string inccurrentdate,string expdate); //returns true if date 1 is further ahead from date 2 (for isExpiring)
        string getexpirationDate();
};

#endif
