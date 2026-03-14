#pragma once

#include <string>
#include <iostream>

using namespace std;
class Notification 
{
private:
    string content;  
    string sendBy;  
    string type; 
public:
    Notification(const string& content, const string& sendBy, const string& type);
    string getContent() const;
    string getSendBy() const;
    string getType() const;
    void setContent(const string& content);
    void setSendBy(const string& sendBy);
    void setType(const string& type);
    void displayNotification() const;
};