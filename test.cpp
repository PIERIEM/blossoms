#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <limits>

// g une grosse bite
// uhq ? 
// oui akhi juste pr le commit
using namespace std;

void wait(int ms)
{
    if (ms > 0)
        this_thread::sleep_for(chrono::milliseconds(ms));
}

class Entity
{
protected:
    string name;
    int hp;
    int maxhp;
    int dmg;
    int potions;

public:
    Entity(const string& e_name, int e_hp, int e_dmg, int e_potions)
        : name(e_name), hp(e_hp), maxhp(e_hp), dmg(e_dmg), potions(e_potions)
    {

    }

    virtual ~Entity()
    {

    }

    const string& getname() const
    {
        return name;
    }

    int gethp() const
    {
        return hp;
    }

    int getmaxhp() const
    {
        return maxhp;
    }

    int getdmg() const
    {
        return dmg;
    }

    int getpotions() const
    {
        return potions;
    }

    bool isPotions() const
    {
        return potions > 0;
    }

    bool isalive() const
    {
        return hp > 0;
    }

    void setname(const string& namee)
    {
        name = namee;
    }

    void sethp(int hpp)
    {
        if (hpp < 0)
            hpp = 0;
        if (hpp > maxhp)
            hpp = maxhp;
        hp = hpp;
    }

    void setdmg(int dmgg)
    {
        dmg = dmgg < 0 ? 0 : dmgg;
    }

    void setstats(const string& s_name, int s_hp, int s_dmg)
    {
        name = s_name;
        maxhp = s_hp;
        hp = s_hp;
        dmg = s_dmg;
    }

    void takedamage(int amount)
    {
        sethp(hp - amount);
    }

    void fullheal()
    {
        hp = maxhp;
    }

    void UsedPotions()
    {
        potions -= 1;
    }
};

class Player : public Entity
{
public:
    Player() : Entity("Hero", 100, 10 ,3)
    {

    }

    Player(int p_hp, int p_dmg, int p_potions) : Entity("Hero", p_hp, p_dmg, p_potions)
    {

    }

    void askname()
    {
        string input;

        while (input.empty())
        {
            cout << "Hello create your username : ";
            if (!getline(cin, input))
                return;
        }
        name = input;
    }
};

class Monster : public Entity
{
public:
    Monster() : Entity("Goblin", 100, 10, 0)
    {

    }

    Monster(const string& m_name, int m_hp, int m_dmg, int m_potions) : Entity(m_name, m_hp, m_dmg, m_potions)
    {

    }
};

void showstats(const string& title, const Entity& target, int step = 0)
{
    cout << title << endl;
    cout << "Name : " << target.getname() << endl;
    wait(step);
    cout << "Healpoints : " << target.gethp() << " / " << target.getmaxhp() << " hp" << endl;
    wait(step);
    cout << "Damages : " << target.getdmg() << endl;
    wait(step);
    cout << "Potions : " << target.getpotions() << endl;
    cout << endl;
}

int readchoice(int minchoice, int maxchoice)
{
    int choice = 0;

    while (true)
    {
        cout << "[1] Attack [2] Sleep [3] Informations on you [4] Quit" << endl;

        if (cin >> choice)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (choice >= minchoice && choice <= maxchoice)
                return choice;
        }
        else
        {
            if (cin.eof())
                return maxchoice;

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        cout << "You enter a wrong number bro try again" << endl << endl;
    }
}

int main()
{
    Player player1(100, 5, 5);
    player1.askname();

    Monster monster1;
    bool secondphase = false;

    cout << endl;
    showstats("Information of the ennemi", monster1);

    while (true)
    {
        if (!monster1.isalive())
        {
            cout << "GG you beat it" << endl;

            if (!secondphase)
            {
                wait(2000);
                cout << "You think ? \n" << endl;
                monster1.setstats("Fallen Soul", 250, 35);
                wait(2000);

                cout << "A soul came from behind you and attack you" << endl;
                player1.takedamage(monster1.getdmg());
                cout << "You lost " << monster1.getdmg() << " hp" << endl;
                cout << "You now have " << player1.gethp() << " hp" << endl << endl;

                showstats("---Info---", monster1, 500);

                wait(1000);
                cout << "You found a sword you now deal 15 damage" << endl << endl;
                player1.setdmg(15);

                secondphase = true;
                continue;
            }

            break;
        }

        if (!player1.isalive())
        {
            cout << "You got beat seriously ???" << endl;
            break;
        }

        bool attacked = false;
        int choice = readchoice(1, 4);

        if (choice == 1)
        {
            cout << "You attack a " << monster1.getname() << endl;
            monster1.takedamage(player1.getdmg());
            cout << "He lost " << player1.getdmg() << " hp" << endl;
            cout << "He now have " << monster1.gethp() << " hp" << endl;
            attacked = true;
        }
        else if (choice == 2)
        {
            if (player1.isPotions())
            {
                player1.fullheal();
                wait(500);
                cout << "Good sleep to be fr" << endl;
                player1.UsedPotions();
                wait(200);
                cout << "You restored all your hp.  \nYou now have " << player1.gethp() << " hp now \n You now have "<< player1.getpotions() << " Potions" <<  endl << endl;
                wait(300);
            }
            else
            {
                cout << "You dont have any potions";
            }
        }
        else if (choice == 3)
        {
            showstats("---Info---", player1);
        }
        else
        {
            cout << "K" << endl;
            break;
        }

        if (attacked && monster1.isalive())
        {
            wait(500);
            cout << "Ennemi attack you \n" << endl;
            wait(500);
            player1.takedamage(monster1.getdmg());
            cout << "You now have " << player1.gethp() << " hp" << endl << endl;
        }
    }

    return 0;
}
