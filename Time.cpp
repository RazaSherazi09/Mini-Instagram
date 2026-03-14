#include "Time.h"
Time::Time()
{
	date = "";
	time = "";
}
Time::Time(string date, string time)
{
	this->date = date;
	this->time = time;
}
void Time::setDate(string date)
{
	this->date = Upper(date);
}
string Time::getDate()
{
	return date;
}
void Time::setTime(string time)
{
	this->time = Upper(time);
}
string Time::getTime()
{
	return time;
}
void Time::printTime()
{
	cout << this->date << " / " << this->time << endl;
}
string Time::Upper(string convert)
{
	string converted = "";
	for (int i = 0; i < convert.size(); i++)
	{
		char local = toupper(convert[i]);
		converted = converted + local;
	}
	return converted;
}
void Time::storeCurrentTime() 
{
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    tm localTime;
    localtime_s(&localTime, &t);
    stringstream dateStream;
    dateStream << 1900 + localTime.tm_year << "-" << setw(2) << setfill('0') << 1 + localTime.tm_mon << "-"<< setw(2) << setfill('0') << localTime.tm_mday;
    date = dateStream.str(); 
    stringstream timeStream;
    timeStream << setw(2) << setfill('0') << localTime.tm_hour << ":"<< setw(2) << setfill('0') << localTime.tm_min << ":"<< setw(2) << setfill('0') << localTime.tm_sec;
    time = timeStream.str();
}