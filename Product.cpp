#include "Product.h"
#include <iostream>
#include <sstream>
#include <cstring>
#include <string>
#include <iomanip>
using namespace std;
const int days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; //dats of each month for endOfMonth

Product::Product(){
    description = "";
    weight = 0;
    expirationDate = "";
}

Product::Product(string d, double w, string e) {
    description = d;
    weight = w;
    expirationDate = e;
}


void Product::print() {
    cout << description << ": Weight: " << weight << "g Best before: " << expirationDate <<endl;
}

string Product::getdata() { //int(weight) used to output 420g instead of 420.000000g 
    return description + ": Weight: " + to_string(int(weight)) + "g Best before: " + expirationDate + "\n";
}

string Product::getexpirationDate() {
    return expirationDate;
}

bool Product::leapYear(int year){ 
    return (year % 400 == 0 || (year % 100 != 0 && year % 4 == 0)) ? true : false; //from lab 5
}

bool Product::endOfMonth(int month,int day,int year)
{
    if (month == 2 && leapYear(year))
        return day == 29; // last day of Feb. in leap year
    else
        return day == days[month];
}

string Product::Increment(string d)
{
    stringstream sd1,sd2,sd3,sday,smonth,syear;
    string s1,s2,s3,tempstring;
    int day, month, year;
    //break up string into 3 integers (day,month,year)
    sd1 << d.substr(0, 2);
    sd1 >> day;
    sd2 << d.substr(3, 2);
    sd2 >> month;
    sd3 << d.substr(6, 4);
    sd3 >> year;
    if (!endOfMonth(month,day,year))
        day++; // increment day
    else
    {
        if (month < 12) // day is end of month and month < 12
        {
            month++; // increment month
            day = 1; // first day of new month
        } // end if
        else // last day of year
        {
            year++; // increment year
            month = 1; // first month of new year
            day = 1; // first day of new month
        } // end else
    }
    //convert int back to string
    sday << day;
    sday >> s1;
    smonth << month;
    smonth >> s2;
    syear << year;
    syear >> s3;

    //fix missing zeros for padding
    if (day < 10)
        s1 = "0" + s1;
    if (month < 10)
        s2 = "0" + s2;
    if (year < 1000)
        s3 = "0" + s3;
    if (year < 100)
        s3 = "0" + s3;
    if (year < 10)
        s3 = "0" + s3;

    //stitch final string together
    d = s1 + "/" + s2 + "/" + s3;
    return d;
}
bool Product::compareDate(string inccurrentdate, string expdate){ //from lab 6
    stringstream sd1,sd2;
    int d1,d2;
    //recreates the string to form 01/02/2009 -> 20090201 and compares the integers
    sd1 << inccurrentdate.substr(6, 4) + inccurrentdate.substr(3, 2) + inccurrentdate.substr(0, 2);
    sd2 << expdate.substr(6, 4) + expdate.substr(3, 2) + expdate.substr(0, 2);
    sd1 >> d1;
    sd2 >> d2;
    return (d1 >= d2);
}
