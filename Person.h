#pragma once
#include <string>
#include <iostream>

using namespace std;

// ------------------------------------------------------------
// Person — abstract base class
// Every human in our system (student or warden) is a Person.
// We keep the common stuff here so we don't repeat ourselves.
// ------------------------------------------------------------
class Person {
protected:
    string name;
    int    age;
    string cnic;   // unique national ID

public:
    Person(const string& name, int age, const string& cnic)
        : name(name), age(age), cnic(cnic) {}

    virtual ~Person() = default;

    // --- getters ---
    string getName() const { return name; }
    int    getAge()  const { return age;  }
    string getCnic() const { return cnic; }

    // --- setters ---
    void setName(const string& n) { name = n; }
    void setAge(int a)            { age  = a; }

    // Pure virtual — each subclass prints its own info
    virtual void displayInfo() const = 0;

    // A small label so we can tell who we're dealing with
    virtual string getRole() const = 0;
};
