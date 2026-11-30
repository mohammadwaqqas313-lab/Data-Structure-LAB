#include <iostream>
using namespace std;

class Order
{
    int id[10];
    string customer[10];
    string product[10];

public:
    Order()
    {
        for(int i = 0; i < 10; i++)
        {
            id[i] = -1;
            customer[i] = "";
            product[i] = "";
        }
    }

    void insert(int o, string c, string p)
    {
        int index = o % 10;

        while(id[index] != -1)
        {
            index = (index + 1) % 10;
        }

        id[index] = o;
        customer[index] = c;
        product[index] = p;
    }

    void display()
    {
        cout << "\nOrder Hash Table\n";

        for(int i = 0; i < 10; i++)
        {
            cout << i << " : ";

            if(id[i] == -1)
                cout << "Empty";
            else
                cout << id[i] << " " << customer[i] << " " << product[i];

            cout << endl;
        }
    }
};

int main()
{
    Order o;

    o.insert(501, "Ali", "Laptop");
    o.insert(511, "Ahmed", "Mobile");
    o.insert(521, "Sara", "Headphones");
    o.insert(506, "Bilal", "Keyboard");
    o.insert(516, "Ayesha", "Mouse");
    o.insert(526, "Hassan", "Monitor");
    o.insert(508, "Fatima", "Printer");
    o.insert(518, "Usman", "Tablet");

    o.display();

    return 0;
}