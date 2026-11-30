#include <iostream>
using namespace std;

class Patient
{
    int id[10];
    string name[10];
    string disease[10];

public:
    Patient()
    {
        for(int i = 0; i < 10; i++)
        {
            id[i] = -1;
            name[i] = "";
            disease[i] = "";
        }
    }

    void insert(int p, string n, string d)
    {
        int index = p % 10;

        while(id[index] != -1)
        {
            index = (index + 1) % 10;
        }

        id[index] = p;
        name[index] = n;
        disease[index] = d;
    }

    void display()
    {
        cout << "\nPatient Hash Table\n";

        for(int i = 0; i < 10; i++)
        {
            cout << i << " : ";

            if(id[i] == -1)
                cout << "Empty";
            else
                cout << id[i] << " " << name[i] << " " << disease[i];

            cout << endl;
        }
    }
};

int main()
{
    Patient p;

    p.insert(201, "Ahmed", "Fever");
    p.insert(211, "Sara", "Flu");
    p.insert(221, "Ali", "Diabetes");
    p.insert(205, "Hassan", "Allergy");
    p.insert(215, "Ayesha", "Asthma");
    p.insert(208, "Bilal", "Fever");

    p.display();

    return 0;
}