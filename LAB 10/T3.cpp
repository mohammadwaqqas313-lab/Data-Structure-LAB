#include <iostream>
using namespace std;

class Registration
{
    int id[10];
    string name[10];
    string course[10];

public:
    Registration()
    {
        for(int i = 0; i < 10; i++)
        {
            id[i] = -1;
            name[i] = "";
            course[i] = "";
        }
    }

    void insert(int r, string n, string c)
    {
        int index = r % 10;

        while(id[index] != -1)
        {
            index = (index + 1) % 10;
        }

        id[index] = r;
        name[index] = n;
        course[index] = c;
    }

    void display()
    {
        cout << "\nRegistration Hash Table\n";

        for(int i = 0; i < 10; i++)
        {
            cout << i << " : ";

            if(id[i] == -1)
                cout << "Empty";
            else
                cout << id[i] << " " << name[i] << " " << course[i];

            cout << endl;
        }
    }
};

int main()
{
    Registration r;

    r.insert(401, "Usman", "CS101");
    r.insert(411, "Fatima", "AI201");
    r.insert(421, "Hamza", "SE301");
    r.insert(406, "Zain", "CS102");
    r.insert(416, "Maryam", "AI202");
    r.insert(426, "Hassan", "SE302");
    r.insert(408, "Ayesha", "CS103");

    r.display();

    return 0;
}