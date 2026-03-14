#pragma once

#include<string>
#include<iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>  

using namespace std;
class Time
{
private:
	string date;
	string time;
public:
	Time();
	Time(string date, string time);
	void setDate(string date);
	void setTime(string time);
	void printTime();
	string getDate();
	string getTime();
	void storeCurrentTime();
	string Upper(string convert);
};
