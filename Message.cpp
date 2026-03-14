#include "Message.h"
Message::Message()
{

}
Message::Message(const string& sender, const string& receiver, const string& content,const Time& sendTimestamp, const Time& receiveTimestamp)
{
    this->sender = sender;
    this->receiver = receiver;
    this->content = content;
    this->sendTimestamp = sendTimestamp;
    this->receiveTimestamp = receiveTimestamp;
}
string Message::getSender() const 
{
    return sender;
}
string Message::getReceiver() const 
{
    return receiver;
}
string Message::getContent() const 
{
    return content;
}
Time Message::getSendTimestamp() const 
{
    return sendTimestamp;
}
Time Message::getReceiveTimestamp() const 
{
    return receiveTimestamp;
}
void Message::setSender(const string& sender)
{
    this->sender = sender;
}
void Message::setReceiver(const string& receiver) 
{
    this->receiver = receiver;
}
void Message::setContent(const string& content) 
{
    this->content = content;
}
void Message::setSendTimestamp(const Time& sendTimestamp) 
{
    this->sendTimestamp = sendTimestamp;
}
void Message::setReceiveTimestamp(const Time& receiveTimestamp) 
{
    this->receiveTimestamp = receiveTimestamp;
}
void Message::displayMessage()
{
    cout << "\t\t\t\t\t\t\t\t\t\t  MESSAGE : " << content << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  SENDER : " << sender << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  SENT AT : ";
    cout << "\t\t\t\t\t\t\t\t\t\t  RECIVER : " << receiver << endl;
    sendTimestamp.printTime();
    cout << "\t\t\t\t\t\t\t\t\t\t  RECIEVED AT : ";
    receiveTimestamp.printTime();
}
