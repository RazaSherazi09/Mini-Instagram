#pragma once 

#include <string>
#include <iostream>
#include "Time.h"

using namespace std;
class Post 
{
private:
    string content; 
    Time timestamp;
    string postedBy; 
public:
    Post();
    Post(const string& content, const Time& timestamp, const string& postedBy);
    void setContent(string content);    
    void setTimestamp(Time mytime);     
    void setPostedBy(string user);       
    void displayPost();
    string getContent() const;       
    string getPostedBy() const;         
    Time getTimestamp() const;  
    string getTime();
};
