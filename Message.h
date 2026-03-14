#pragma once 

#include <string>
#include <stack>
#include <iostream>
#include "Time.h" 

using namespace std;
class Message
{
private:
    string sender;      
    string receiver;    
    string content;      
    Time sendTimestamp;  
    Time receiveTimestamp;

public:
    Message();
    Message(const string& sender, const string& receiver, const string& content,const Time& sendTimestamp, const Time& receiveTimestamp);
    string getSender() const;
    string getReceiver() const;
    string getContent() const;
    Time getSendTimestamp() const;
    Time getReceiveTimestamp() const;
    void setSender(const string& sender);
    void setReceiver(const string& receiver);
    void setContent(const string& content);
    void setSendTimestamp(const Time& sendTimestamp);
    void setReceiveTimestamp(const Time& receiveTimestamp);
    void displayMessage();
};

