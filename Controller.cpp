#include "Controller.h"
#include <iostream>
using namespace std;
Controller::Controller() : currentUser("") {}
void Controller::signup(const string& username, const string& password, const string& city)
{
    string temp;
    if (userCredentials.search(username, temp))
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << USERNAME ALREADY EXIST >>" << endl << endl;
        return;
    }
    Profile newUser(username, password, city);
    socialNetwork.addUser(newUser);
    userCredentials.insert(username, password);
}
bool Controller::login(const string& username, const string& password)
{
    string storedPassword;
    if (!userCredentials.search(username, storedPassword) || storedPassword != password)
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << INVALID USERNAME OR PASSWORD >>" << endl << endl;
        return false;
    }
    currentUser = username;
    Time loginTime;
    loginTime.storeCurrentTime();
    socialNetwork.getUser(currentUser).setLastLoginTimestamp(loginTime);
    cout << endl << "\t\t\t\t\t\t\t\t\t\t  << " << currentUser << " LOGGED IN SUCCESSFULLY >>" << endl << endl;
    return true;
}
void Controller::logout()
{
    if (currentUser.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO USER CURRENTLY LOGGED IN >>" << endl << endl;
        return;
    }
    cout << "\t\t\t\t\t\t\t\t\t\t  << " << currentUser << " LOGGED OUT >>" << endl << endl;
    currentUser = "";
}
void Controller::sendFollowRequest(const string& toUsername)
{
    if (currentUser.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO USER CURRENTLY LOGGED IN >>" << endl << endl;
        return;
    }

    if (currentUser == toUsername)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << YOU CANNOT FOLLOW YOURSELF >>" << endl << endl;
        return;
    }
    if (socialNetwork.isFollowRequestSent(currentUser, toUsername))
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << FOLLOW REQUEST ALREADY SENT >>" << endl << endl;
    }
    if (socialNetwork.isAlreadyFollowing(currentUser, toUsername))
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << ALREADY FOLLOWING >>" << endl << endl;
        return;
    }
    socialNetwork.sendFollowRequest(currentUser, toUsername);
}
void Controller::acceptFollowRequest()
{
    if (currentUser.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO USER CURRENTLY LOGGED IN >>" << endl << endl;
        return;
    }
    Queue<string> tfollowRequests;
    socialNetwork.getFollowRequests(currentUser, tfollowRequests);
    if (tfollowRequests.isEmpty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO PENDING REQUESTS >>" << endl << endl;
        return;
    }
    string selectedRequester = tfollowRequests.peekFront();
    cout << "\t\t\t\t\t\t\t\t\t\t  PENDING FOLLOW REQUEST FROM : " << selectedRequester << endl<<endl;
    int choice;
    cout << "\t\t\t\t\t\t\t\t\t\t  1.ACCEPT REQUEST" << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  2.DECLINE REQUEST" << endl;
    cout << "\t\t\t\t\t\t\t\t\t\t  CHOICE : ";
    while (!(cin >> choice) || choice < 1 || choice > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\t\t\t\t\t\t\t\t\t\t  << INVALID CHOICE >>" << endl;
        cout << "\t\t\t\t\t\t\t\t\t\t  TRY AGAIN : ";
    }
    cout << endl;
    cin.ignore();
    if (choice == 1)
    {
        socialNetwork.acceptFollowRequest(selectedRequester, currentUser);
        cout << "\t\t\t\t\t\t\t\t\t\t  << FOLLOW REQUEST FROM " << selectedRequester << " HAS BEEN ACCEPTED AND THEY ARE NOTIFIED >>" << endl;
    }
    else if (choice == 2)
    {
        socialNetwork.declineFollowRequest(selectedRequester, currentUser);
        socialNetwork.notifyUser(selectedRequester, currentUser + " HAS DECLINED YOUR FOLLOW REQUEST !");
        cout << "\t\t\t\t\t\t\t\t\t\t  << FOLLOW REQUEST FROM " << selectedRequester << " HAS BEEN DECLINED AND THEY ARE NOTIFIED >>" << endl;
    }
}
void Controller::viewFollowers() const 
{
    if (currentUser.empty()) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << LOGIN TO VIEW FOLLOWERS >>" << endl;
        return;
    }
    socialNetwork.viewFollowers(currentUser);
}
void Controller::viewFollowing() const 
{
    if (currentUser.empty()) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << LOGIN TO VIEW FOLLOWERS >>" << endl;
        return;
    }
    socialNetwork.viewFollowing(currentUser);
}
void Controller::createPost(const string& content) 
{
    if (currentUser.empty()) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t << LOGIN TO POST >>" << endl;
        return;
    }
    Time postTime;
    postTime.storeCurrentTime();
    Post newPost(content, postTime, currentUser);
    socialNetwork.getUser(currentUser).addPost(newPost);
    cout << "\t\t\t\t\t\t\t\t\t\t << POST CREATED SUCCESSFULLY >>" << endl << endl;
}
void Controller::viewProfile() 
{
    if (currentUser.empty()) 
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << LOGIN TO VIEW PROFILE >>" << endl;
        return;
    }
    socialNetwork.viewProfile(currentUser);
}
void Controller::sendMessage()
{
    if (currentUser.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO USER CURRENTLY LOGGED IN >>" << endl << endl;
        return;
    }
    vector<string> followers = socialNetwork.getFollowersList(currentUser);
    if (followers.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << YOU HAVE NO FOLLOWERS TO SEND A MESSAGE >>" << endl << endl;
        return;
    }
    cout << "\t\t\t\t\t\t\t\t\t\t  || YOUR FOLLOWERS ||" << endl;
    for (size_t i = 0; i < followers.size(); ++i)
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  " << i + 1 << ". " << followers[i] << endl;
    }
    int choice;
    cout << "\t\t\t\t\t\t\t\t\t\t  CHOOSE A FOLLOWER TO MESSAGE [ 1-" << followers.size() << " ] : ";
    while (!(cin >> choice) || choice < 1 || choice > static_cast<int>(followers.size()))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\t\t\t\t\t\t\t\t\t\t  << INVALID CHOICE >>" << endl;
        cout << "\t\t\t\t\t\t\t\t\t\t  TRY AGAIN : ";
    }
    cin.ignore();
    string recipient = followers[choice - 1];
    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER YOUR MESSAGE: ";
    string content;
    getline(cin, content);
    if (content.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << MESSAGE CANNOT BE EMPTY >>" << endl << endl;
        return;
    }
    cout << endl;
    Time sendTime, receiveTime;
    sendTime.storeCurrentTime();
    receiveTime.storeCurrentTime();
    Message newMessage(currentUser, recipient, content, sendTime, receiveTime);
    socialNetwork.sendMessage(currentUser, recipient, newMessage);
}
void Controller::viewMessages()
{
    if (currentUser.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << PLEASE LOGIN TO VIEW MESSAGES >>" << endl;
        return;
    }
    socialNetwork.viewMessages(currentUser);
}

void Controller::viewNotifications() 
{
    if (currentUser.empty())
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << LOGIN TO VIEW NOTIFICATIONS >>" << endl << endl;
        return;
    }
    socialNetwork.viewNotifications(currentUser);
}
void Controller::resetPassword()
{
    StringCheck checker;
    string username, city, newPassword;
    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER USER NAME : ";
    getline(cin, username);
    Profile* user = socialNetwork.getProfileByUsername(username); 
    if (user == nullptr)
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << INVALID USERNAME >>" << endl << endl;
        return;
    }
    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER CITY : ";
    getline(cin, city);
    if (user->getCity() == city)
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << VERIFICATION SUCCESSFUL >>" << endl << endl;
        cout << "\t\t\t\t\t\t\t\t\t\t  ENTER NEW PASSWORD : ";
        getline(cin, newPassword);
        while (checker.passwordChecker(newPassword))
        {
            cout << "\t\t\t\t\t\t\t\t\t\t  INVALID PASSWORD !" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ENTER PASSWORD AGAIN : ";
            getline(cin, newPassword);
        }
        user->setPassword(newPassword);
        userCredentials.insert(username, newPassword);
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << PASSWORD UPDATED SUCCESSFULLY >>" << endl << endl;
    }
    else
    {
        cout << endl << "\t\t\t\t\t\t\t\t\t\t  << VERIFICATION FAILED >>" << endl << endl;
    }
}
void Controller::searching()
{
    if (currentUser.empty())
    {
        cout << "\t\t\t\t\t\t\t\t\t\t  << NO USER CURRENTLY LOGGED IN >>" << endl << endl;
        return;
    }
    string searchUsername;
    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER THE USERNAME TO SEARCH: ";
    getline(cin, searchUsername);
    cout << endl;
    socialNetwork.searchUser(currentUser, searchUsername);
}

void Controller::displayMenu()
{
    StringCheck checker;
    int choice;
    while (true)
    {
        if (currentUser.empty())
        {
            cout << "\t\t\t\t\t\t\t\t\t\t     ||||||||||||||||||||||||||||||||||||||||||||||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t    ||                                            ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   ||               I N S T A G R A M              ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                                                ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                     ||||||                     ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                   ||      ||                   ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                 ||          ||                 ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                 ||          ||                 ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                   ||      ||                   ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                     ||||||                     ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   ||                                              ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t    ||                                            ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t     ||||||||||||||||||||||||||||||||||||||||||||||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t      " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t      " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t      " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t                        1.SIGN UP " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t                        2.LOGIN" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t                        3.FORGET PASSWORD" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t                        4.EXIT" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t                        CHOICE : ";
            while (!(cin >> choice) || choice < 1 || choice > 4)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\t\t\t\t\t\t\t\t\t\t                        INVALID CHOICE !" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t                        TRY AGAIN : ";
            };
            cin.ignore();
            system("pause");
            system("cls");
            string username, password, city;
            switch (choice)
            {
            case 1:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||          S I G N    U P         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ENTER USER NAME : ";
                getline(cin, username);
                while (checker.nameChecker(username))
                {
                    cout << "\t\t\t\t\t\t\t\t\t\t  SYMBOL NOT ALLOWED !" << endl;
                    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER NAME AGAIN : ";
                    getline(cin, username);
                }
                cout << "\t\t\t\t\t\t\t\t\t\t  ENTER PASSWORD : ";
                getline(cin, password);
                while (checker.passwordChecker(password))
                {
                    cout << "\t\t\t\t\t\t\t\t\t\t  INVALID PASSWORD !" << endl;
                    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER PASSWORD AGAIN : ";
                    getline(cin, password);
                }
                cout << "\t\t\t\t\t\t\t\t\t\t  ENTER CITY : ";
                getline(cin, city);
                while (checker.alphabetChecker(city))
                {
                    cout << "\t\t\t\t\t\t\t\t\t\t  INVALID CITY !" << endl;
                    cout << "\t\t\t\t\t\t\t\t\t\t  ENTER CITY AGAIN : ";
                    getline(cin, city);
                }
                signup(username, password, city);
                break;
            case 2:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||           L O G  I N            |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ENTER USER NAME : ";
                getline(cin, username);
                cout << "\t\t\t\t\t\t\t\t\t\t  ENTER PASSWORD : ";
                getline(cin, password);
                login(username, password);
                break;
            case 3:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||          RESET PASSWORD         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                resetPassword();
                break;
            case 4:
                cout << endl << "\t\t\t\t\t\t\t\t\t\t  << APP CLOSED >>" << endl << endl;
                return;
            }
            system("pause");
            system("cls");
        }
        else 
        {
            cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t |||             MAIN MENU           |||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
            cout << endl << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   1.LOG OUT " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   2.SEND FOLLOW REQUEST " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   3.FOLLOW REQUESTS " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   4.CREATE POST" << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   5.VIEW MY PROFILE " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   6.SEND MESSAGES " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   7.VIEW MESSAGES " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   8.VIEW NOTIFICATIONS " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   9.VIEW FOLLOWERS " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   10.VIEW FOLLOWING " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   11.SEARCH USERS " << endl;
            cout << "\t\t\t\t\t\t\t\t\t\t   CHOICE :  ";
            while (!(cin >> choice) || choice < 1 || choice > 11)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\t\t\t\t\t\t\t\t\t\t                        INVALID CHOICE !" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t                        TRY AGAIN : ";
            };
            cin.ignore();
            system("pause");
            system("cls");
            string username, content;
            switch (choice) 
            {
            case 1:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||             LOG OUT             |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                logout();
                break;
            case 2:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||          FOLLOW REQUEST         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t ENTER USERNAME TO SEND FOLLOW REQUEST TO : ";
                getline(cin, username);
                sendFollowRequest(username);
                break;
            case 3:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||           REQUESTS LIST         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                acceptFollowRequest();
                break;
            case 4:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||            CREATE POST          |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t ENTER POST CONTENT : ";
                getline(cin, content);
                cin.ignore();
                while (checker.postChecker(content))
                {
                    cout << "\t\t\t\t\t\t\t\t\t\t << INVALID INPUT >>" << endl;
                    cout << "\t\t\t\t\t\t\t\t\t\t TRY AGAIN : ";
                    getline(cin, content);
                }
                createPost(content);
                break;
            case 5:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||          P R O F I L E          |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                viewProfile();
                break;
            case 6:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||           SEND MESSAGES         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                sendMessage();
                break;
            case 7:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||           VIEW MESSAGES         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                viewMessages();
                break;
            case 8:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||           NOTIFICATIONS         |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                viewNotifications();
                break;
            case 9:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||             FOLLOWERS           |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                viewFollowers();
                break;
            case 10:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||             FOLLOWING           |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                viewFollowing();
                break;
            case 11:
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t |||              SEARCH             |||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t  ||                                 ||" << endl;
                cout << "\t\t\t\t\t\t\t\t\t\t   |||||||||||||||||||||||||||||||||||" << endl;
                cout << endl << endl;
                searching();
                break;
            }
            cin.ignore();
            system("pause");
            system("cls");
        }
    }
}
