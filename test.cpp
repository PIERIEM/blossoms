#include <iostream>
#include <chrono>
#include <thread>
#include <string>

// g une grosse bite

using namespace std;


class Player {
private:    
    string name;
    int hp;
    int dmg;

public:
    Player(): hp(100) , dmg(10)
    {

    }

    Player(int p_hp, int p_dmg): hp(p_hp), dmg(p_dmg)
    {
        cout << "Hello create your username : " ;
        getline(cin , name);
    }

    ~Player()
    {

    }

    int gethp() const 
    {
        return hp;
    }

    int getdmg() const
    {
        return dmg;
    }

    const string& getname() const
    {
        return name;
    }

    void sethp(int hpp)
    {
        hp = hpp;
    }

    void setdmg(int dmgg)
    {
        dmg = dmgg;
    }

    void setname(string namee)
    {
        name = namee;
    }
    
};


class Monster
{
private:
    string name;
    int hp;
    int dmg;

public:
    Monster() : name("Goblin"), hp(100), dmg(10)
    {

    }

    Monster(string& m_name, int m_hp, int m_dmg) : name(m_name), hp(m_hp), dmg(m_dmg)
    {

    }

    ~Monster()
    {
        cout << "destruction" << endl;
    }

    int gethp() const 
    {
        return hp;
    }

    int getdmg() const
    {
        return dmg;
    }

    const string& getname() const
    {
        return name;
    }

    void sethp(int hpp)
    {
        hp = hpp;
    }

    void setdmg(int dmgg)
    {
        dmg = dmgg;
    }

    void setname(string namee)
    {
        name = namee;
    }

};

int main()
{
    Player player1(100, 5);
    Monster monster1;
    
    
    int choice = 0;
    int n = 0;
    
    
    cout << " " << endl;
    cout << "Information of the ennemi " << endl;
    cout << "Name of the monster : " << monster1.getname() << endl;
    cout << "He does " << monster1.getdmg() << " dmg" << endl;
    cout << "He have " << monster1.gethp() << " hp " << endl;
    cout << " " << endl;
    
    while (true)
    {
        if (monster1.gethp() <= 0 )
        {
            cout << "GG you beat it " << endl;
            if (n == 0)
            {
                this_thread::sleep_for(chrono::seconds(2));
                cout << "You think ? " << endl;
                monster1.setname("Fallen Soul");
                monster1.sethp(250); 
                monster1.setdmg(35);
                this_thread::sleep_for(chrono::seconds(2));

                cout << "A soul came from behind you and attack you " << endl;
                cout << "You lost " << monster1.getdmg() << " hp" << endl;
                cout << " " << endl;
                
                cout << "---Info---" << endl;
                cout << "Name : " << monster1.getname() << endl;
                this_thread::sleep_for(chrono::milliseconds(500));
                cout << "Healpoints : " << monster1.gethp() << " hp" << endl;
                this_thread::sleep_for(chrono::milliseconds(500));
                cout << "Damages : " << monster1.getdmg() << endl;
                this_thread::sleep_for(chrono::milliseconds(500));
                
                player1.sethp(player1.gethp() - monster1.getdmg());
                this_thread::sleep_for(chrono::seconds(1));
                cout << "You found a sword you now deal 15 damage" << endl;
                player1.setdmg(15);

                n = 1;
                continue;
            }
            else
            {
                break;
            }
        }
        else if (player1.gethp() <= 0 )
        {
            cout << "You got beat seriously ??? " << endl;
            break;
        }
        
        int i = 0;

        cout << "[1] attack [2] Sleep [3] Informations on you [4] Quit" << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        cin >> choice;

        if (choice == 1)
        {
            cout << "You attack a " << monster1.getname() << endl;
            cout << "He lost " << player1.getdmg() << " hp" << endl;
            monster1.sethp(monster1.gethp() - player1.getdmg());
            cout << "He now have " << monster1.gethp() << endl;
            cout << '\n' << endl;
            i = 1;
        }
        else if (choice == 2)
        {
            player1.sethp(100);
            cout << "Good sleep to be fr " << endl;
            cout << "You restored all your hp | " << "You have " << player1.gethp() << " hp now" << endl;
            cout << " " << endl;
        }
        else if (choice == 3)
        {
            cout << "Name : " << player1.getname() << endl;
            cout << "hp : " << player1.gethp() << endl;
            cout << "Dmg : " << player1.getdmg() << endl;
            cout << " " << endl;
        }
        else if (choice == 4)
        {
            cout << "K" << endl;
            break;
        }
        else
        {
            cout << " You enter a wrong number bro try again" << endl;
        }
        
        if (i == 1)
        {
            this_thread::sleep_for(chrono::milliseconds(500));
            cout << "Ennemi attack you" << endl;
            player1.sethp(player1.gethp() - monster1.getdmg());
            cout << "You now have " << player1.gethp() << " hp";
        }
        cout << " " << endl;
    }
    cin.ignore(1000, '\n');
    return 0; 
}  
