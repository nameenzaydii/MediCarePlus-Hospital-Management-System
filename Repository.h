
#ifndef REPOSITORY_H
#define REPOSITORY_H

#include <iostream>
#include <vector>
#include <string>
using namespace std;

template <class T>
class Repository
{
private:
    vector<T*> records;

public:

    // Add a record
    bool add(T* item)
    {
        if (item == nullptr)
            return false;

        // Check duplicate ID
        if (find(item->getId()) != nullptr)
        {
            cout << "Duplicate ID! Record not added." << endl;
            return false;
        }

        records.push_back(item);
        cout << "Record added successfully." << endl;
        return true;
    }

    // Find a record by ID
    T* find(string id)
    {
        for (T* item : records)
        {
            if (item->getId() == id)
                return item;
        }

        return nullptr;
    }

    // Remove a record by ID
    bool remove(string id)
    {
        for (auto it = records.begin(); it != records.end(); ++it)
        {
            if ((*it)->getId() == id)
            {
                records.erase(it);
                cout << "Record removed successfully." << endl;
                return true;
            }
        }

        cout << "Record not found." << endl;
        return false;
    }

    // Display all records
    void display()
    {
        if (records.empty())
        {
            cout << "Repository is empty." << endl;
            return;
        }

        for (T* item : records)
        {
            item->display();
            cout << "-------------------" << endl;
        }
    }
};

#endif
