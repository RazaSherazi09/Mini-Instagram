#include "Post.h"
Post::Post() {}
Post::Post(const string& content, const Time& timestamp, const string& postedBy)
{
    this->content = content;
    this->postedBy = postedBy;
    this->timestamp = timestamp;
}
void Post::setContent(string content) 
{
    this->content = content;
}
void Post::setTimestamp(Time mytime) 
{
    this->timestamp = mytime;
}
void Post::setPostedBy(string user) 
{
    this->postedBy = user;
}
string Post::getContent() const 
{
    return content;
}
Time Post::getTimestamp() const 
{
    return timestamp;
}
string Post::getPostedBy() const 
{
    return postedBy;
}
void Post::displayPost() 
{
    cout << "\t\t\t\t\t\t\t\t\t\t  POSTED BY : " << postedBy << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  POST : " << content << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  POSTED DATE/TIME : ";
    timestamp.printTime();
}
string Post::getTime()
{
    string date = this->timestamp.getDate();
    string time = this->timestamp.getTime();
    return date + " / " + time;
}
