#include "Notification.h"
Notification::Notification(const string& content, const string& sendBy, const string& type)
    : content(content), sendBy(sendBy), type(type) {}
string Notification::getContent() const
{
    return content;
}
string Notification::getSendBy() const 
{
    return sendBy;
}
string Notification::getType() const 
{
    return type;
}
void Notification::setContent(const string& content) 
{
    this->content = content;
}
void Notification::setSendBy(const string& sendBy) 
{
    this->sendBy = sendBy;
}
void Notification::setType(const string& type) 
{
    this->type = type;
}
void Notification::displayNotification() const 
{
    cout << "\t\t\t\t\t\t\t\t\t\t  NOTIFICATION TYPE : " << type << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  CONTETNT : " << content << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  SENT BY : " << sendBy << endl;
}
