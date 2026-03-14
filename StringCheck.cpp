#include"StringCheck.h"
bool StringCheck::nameChecker(string name)
{
	if (name.empty())
	{
		return true;
	}
	bool flag=false;
	for (int i = 0; i < name.size(); i++)
	{
		if ( isalpha(name[i]) || isdigit(name[i]) || (name[i] == '_') || (name[i] == '-'))
		{
			flag = false;
		}
		else
		{
			return true;
		}
	}
	return flag;
}
bool StringCheck::passwordChecker(string password)
{
    
    if (password.empty()) 
    {
        return true;
    }
    if (password.length() < 8)
    {
        return true;
    }
    bool hasNumber = false;
    bool hasSpecialChar = false;
    bool hasComma = false;
    for (char ch : password)
    {
        if (isdigit(ch))
        {
            hasNumber = true;
        }
        if (ch==',')
        {
            hasComma = true;
        }
        else if (ispunct(ch)) 
        {
            hasSpecialChar = true;
        }
        if (hasNumber && hasSpecialChar) 
        {
            break;
        }
    }
    if (hasComma)
    {
        return true;
    }
    return !(hasNumber && hasSpecialChar);
}
bool StringCheck::alphabetChecker(string check)
{
    if (check.empty())
    {
        return true;
    }
    bool flag = false;
    for (int i = 0; i < check.size(); i++)
    {
        if (isalpha(check[i]))
        {
            flag = false;
        }
        else
        {
            return true;
        }
    }
    return flag;
}
bool StringCheck::postChecker(string check)
{
    if (check.empty())
    {
        return true;
    }
    else
    {
        return false;
    }
}