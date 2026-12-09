#include<iostream>
#include<fstream>
using namespace std;

class Atm
{
    string name, bank;
    int pin;
    float balance;

public:

    // ?? Check if PIN already exists
    bool pinExists(int p)
    {
        ifstream fin("atm1.txt");
        string n, b;
        int pi;
        float bal;

        while(fin >> n >> b >> pi >> bal)
        {
            if(pi == p)
            {
                fin.close();
                return true;
            }
        }
        fin.close();
        return false;
    }

    // ?? Register new user
    void registerUser()
    {
        cout<<"\n--- NEW USER REGISTRATION ---\n";

        cout<<"Enter name           :";
        cin>>name;

        cout<<"Enter bank name      : ";
        cin>>bank;

        do
        {
            cout<<"Enter PIN            :";
            cin>>pin;

            if(pinExists(pin))
                cout<<"PIN already exists! Try another.\n";

        } while(pinExists(pin));

        cout<<"Enter initial balance: ";
        cin>>balance;

        ofstream fout("atm1.txt", ios::app);
        fout << name << " " << bank << " " << pin << " " << balance << endl;
        fout.close();

        cout<<"Account created successfully!\n";
    }

    // ?? Login existing user
    bool login()
    {
        int enteredPin;
        cout<<"\nEnter your PIN: ";
        cin>>enteredPin;

        ifstream fin("atm1.txt");
        bool found = false;

        while(fin >> name >> bank >> pin >> balance)
        {
            if(pin == enteredPin)
            {
                found = true;
                break;
            }
        }
        fin.close();

        if(found)
        {
            cout<<"\nWelcome " << name << "!\n";
            return true;
        }
        else
        {
            cout<<"Invalid PIN!\n";
            return false;
        }
    }

    // ?? Update file after transaction
    void updateFile()
    {
        ifstream fin("atm1.txt");
        ofstream fout("temp.txt");

        string n, b;
        int pi;
        float bal;

        while(fin >> n >> b >> pi >> bal)
        {
            if(pi == pin)
            {
                fout << name << " " << bank << " " << pin << " " << balance << endl;
            }
            else
            {
                fout << n << " " << b << " " << pi << " " << bal << endl;
            }
        }

        fin.close();
        fout.close();

        remove("atm1.txt");
        rename("temp.txt", "atm1.txt");
    }

    void deposit()
    {
        float amt;
        cout<<"Enter amount to deposit: ";
        cin>>amt;

        if(amt <= 0)
        {
            cout<<"Invalid amount!\n";
            return;
        }

        balance += amt;
        updateFile();

        cout<<"Deposited successfully\nBalance: "<<balance<<"\n";
    }

    void withdraw()
    {
        float amt;
        float min = 1500;

        cout<<"Enter amount to withdraw: ";
        cin>>amt;

        if(amt <= 0)
            cout<<"Invalid amount\n";
        else if(amt > balance)
            cout<<"Insufficient balance\n";
        else if(balance - amt < min)
            cout<<"Minimum balance must be 1500\n";
        else
        {
            balance -= amt;
            updateFile();
            cout<<"Collect your cash\nBalance: "<<balance<<"\n";
        }
    }

    void checkBalance()
    {
        cout<<"Current balance: "<<balance<<"\n";
    }

    void menu()
    {
        int ch;
        do
        {
            cout<<"\n--- ATM MENU ---";
            cout<<"\n1. Deposit";
            cout<<"\n2. Withdraw";
            cout<<"\n3. Check Balance";
            cout<<"\n4. Exit";
            cout<<"\nEnter choice: ";
            cin>>ch;

            switch(ch)
            {
                case 1: 
				{
				  deposit();
				   break;
				}                
				case 2:
				{
				  withdraw();
				   break;
			    }
                case 3:
				{
				  checkBalance(); 
				  break;
			    }
                case 4:
				{
				  cout<<"Thank you!\n"; 
				  break;
		    	}
                default: cout<<"Invalid choice\n";
            }

        } while(ch != 4);
    }
};

int main()
{
    Atm a;
    int choice;

    do
    {
        cout<<"\n====== ATM SYSTEM ======";
        cout<<"\n1. New User";
        cout<<"\n2. Existing User";
        cout<<"\n3. Exit";
        cout<<"\nEnter choice: ";
        cin>>choice;

        switch(choice)
        {
            case 1:
            {
                a.registerUser();
                break;
             
            }
            case 2:
            {
                if(a.login())
                  {
					  a.menu();
				 }
                break;
            }
            case 3:
            {
		    cout<<"Exiting...\n";
                break;
            }
            default:
                cout<<"Invalid choice\n";
        }

    } while(choice != 3);

    return 0;
}
