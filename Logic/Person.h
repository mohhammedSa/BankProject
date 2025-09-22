#pragma once
#include <iostream>
#include <string>
using namespace std;

class ClsPerson
{
private:
    string _FirstName, _LastName, _Email, _PhoneNumber;

public:
    ClsPerson() {}
    
    ClsPerson(string fname, string lname, string email, string phNumber)
    {
        _FirstName = fname;
        _LastName = lname;
        _Email = email;
        _PhoneNumber = phNumber;
    };

    void setFirstName(string fname)
    {
        _FirstName = fname;
    }

    string getFirstName()
    {
        return _FirstName;
    }

    void setLastName(string lname)
    {
        _LastName = lname;
    }

    string getLastName()
    {
        return _LastName;
    }

    void setEmail(string email)
    {
        _Email = email;
    }

    string getEmail()
    {
        return _Email;
    }

    void setPhoneNumber(string PhNumber)
    {
        _PhoneNumber = PhNumber;
    }

    string getPhoneNumber()
    {
        return _PhoneNumber;
    }

    string FullName()
    {
        return _FirstName + " " + _LastName;
    }
};