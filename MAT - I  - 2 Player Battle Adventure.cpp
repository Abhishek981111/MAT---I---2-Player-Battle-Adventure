// MAT - I  - 2 Player Battle Adventure.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
using namespace std;
#define MAX_HEALTH 250

enum PlayerType
{
    Kenshi1 = 1, Ermac1, Goro1
};

class Player
{
protected:
    int health;
    int baseDamage;
    int minHeal;
    int maxHeal;
    int minAdditionalDamage;
    int maxAdditionalDamage;
    bool specialAbilityUsed;
    PlayerType type;

public:
    Player()
    {
        health = 0;
        baseDamage = 0;
        minHeal = 0;
        maxHeal = 0;
        minAdditionalDamage = 0;
        maxAdditionalDamage = 0;
        specialAbilityUsed = false;
    }

    int getPlayerHealth()
    {
        return health;
    }

    int getPlayerDamage()
    {
        return baseDamage;
    }

    PlayerType getPlayerType()
    {
        return type;
    }

    virtual int Attack() = 0;
    virtual void IncreaseHealth() = 0;
    virtual void DecreaseHealth(int) = 0;
    virtual void SpecialAbility() = 0;

    int HealCalculation()
    {
        srand(time(0));
        int randomHeal = minHeal + (rand() % (maxHeal - minHeal));
        return randomHeal;
    }

    int AdditionalDamageCalculation()
    {
        srand(time(0));
        int randomDamage = minAdditionalDamage + (rand() % (maxAdditionalDamage - minAdditionalDamage));
        return randomDamage;
    }
    virtual ~Player() = default;
};

class Kenshi : public Player
{
private:
    int previousDamage;
public:
    Kenshi()
    {
        type = PlayerType::Kenshi1;
        health = 250;
        baseDamage = 30;
        minHeal = 10;
        maxHeal = 15;
        minAdditionalDamage = 28;
        maxAdditionalDamage = 32;
    }

    int Attack()
    {
        int giveDamage = baseDamage + AdditionalDamageCalculation();
        cout << "Kenshi attacks with his katana, enemy gets damaged by " << giveDamage << " points" << endl;
        return giveDamage;
    }

    void IncreaseHealth()
    {
        cout << "Kenshi trying to heal himself by taking energy boosters_._._._." << endl;
        int hp = HealCalculation();
        cout << "Kenshi's health is increased by " << hp << "points" << endl;
        health = health + hp;
    }

    void DecreaseHealth(int temp)
    {
        previousDamage = temp;
        cout << "Kenshi is attacked with " << previousDamage << " damage" << endl;
        health = health - previousDamage;
    }

    void SpecialAbility()
    {
        if (specialAbilityUsed)
        {
            cout << "You already used the special ability for your player." << endl;
        }
        else
        {
            cout << "Kenshi choose to use the special ability, the damage of last turn will be reversed" << endl;
            health = health + previousDamage;
            cout << "Health restored by " << previousDamage << " points";
            specialAbilityUsed = true;
        }
    }
};

class Ermac : public Player
{
private: bool isHealDoubled;
public:

    Ermac()
    {
        type = PlayerType::Ermac1;
        health = 235;
        baseDamage = 27;
        minHeal = 15;
        maxHeal = 20;
        minAdditionalDamage = 25;
        maxAdditionalDamage = 30;
        isHealDoubled = false;
    }

    void IncreaseHealth()
    {
        int hp = HealCalculation();
        if (isHealDoubled)
        {
            hp = hp * 2;
            isHealDoubled = false;
        }
        cout << "Ermac decided to heal" << endl;
        cout << "Health is increased by " << hp << " points." << endl;
        health = health + hp;
    }

    void DecreaseHealth(int temp)
    {
        cout << "Decreasing health by " << temp << " points." << endl;
        health = health - temp;
    }

    int Attack()
    {
        int giveDamage = baseDamage + AdditionalDamageCalculation();
        cout << "Ermac attacked with his wrath hammer and dealt a damage of " << giveDamage << " points to the enemy." << endl;
        return giveDamage;
    }

    void SpecialAbility()
    {
        if (specialAbilityUsed)
        {
            cout << "You have already used player's special ability" << endl;
        }
        else
        {
            cout << "Ermac uses power of the dead from outworld to double heal himself" << endl;
            specialAbilityUsed = true;
            isHealDoubled = true;
        }
    }

};

class Goro : public Player
{
private: bool isEnemyInCatchingDistance;
public:

    Goro()
    {
        type = PlayerType::Goro1;
        health = 220;
        baseDamage = 25;
        minHeal = 20;
        maxHeal = 25;
        minAdditionalDamage = 35;
        maxAdditionalDamage = 40;
        bool isEnemyInCatchingDistance = false;
    }

    void IncreaseHealth()
    {
        cout << "Goro decided to increase health by taking energy boosters." << endl;
        int hp = HealCalculation();
        cout << "Health increased by " << hp << " points." << endl;
        health = health + hp;
    }

    void DecreaseHealth(int temp) {
        cout << "Goro's health decreased by " << temp << " points." << endl;
        health = health - temp;
    }

    int Attack()
    {
        int giveDamage = baseDamage + AdditionalDamageCalculation();
        if (isEnemyInCatchingDistance)
        {
            isEnemyInCatchingDistance = false;
            cout << "*2 times damage to the enemy" << endl;
            giveDamage = giveDamage * 2;
        }
        cout << "Goro attacks with a powerful punch and deals damage of " << giveDamage << " points.";
        return giveDamage;
    }

    void SpecialAbility()
    {
        if (specialAbilityUsed)
        {
            cout << "You already used the players special ability." << endl;
        }
        else
        {
            cout << "Goro unlocks his special ability and gets into rage mode to unleash hell on opponents" << endl;
            isEnemyInCatchingDistance = true;
            specialAbilityUsed = true;
        }
    }
};

class GameLogic
{
public:
    void NecessaryInfo()
    {
        Rules();
        PlayerInfo();
        PlayerGuide();
    }

private:
    void Rules()
    {
        cout << "Welcome to 2 Player Battle Game" << endl;
        cout << "Rules:" << endl;
        cout << "1) Each player has only one turn at a time" << endl;
        cout << "2) Each player has different Damages, Heals, Additional Damages and Special Ability" << endl;
        cout << "Note: Each Special Ability has 20% probability." << endl;
        cout << "3) The one's health is below 0 will die and lose the game... " << endl;
        cout << "4) Player can have two options in its turn, either to damage the other player or to heal himself." << endl;
        cout << "5) Press H to heal or D to damage." << endl;
    }

    void PlayerInfo()
    {
        cout << "\nTypes of players in the game are :" << endl;
        cout << endl;
        cout << "1. Kenshi :- Kenshi is a master of martial arts. He uses sword as his companion weapon also highly trained in physical combat as well. Kenshi has developed so much control over his mind that he fights with his eyes blindfolded." << endl << endl;
        cout << "2. Ermac :- Ermac is a fearsome character. He comes from the outworld realm. He uses a wrath hammer as his companion weapon. When he beat any opponent he catches their soul and burns them in outworld realm." << endl << endl;
        cout << "3. Goro :- Goro is a huge green powerful beast. He has four arms with huge physical strength. His rage is his ultimate power to unleash carnage upon the enemies." << endl << endl;
    }

    void PlayerGuide()
    {
        cout << endl << endl;
        cout << "There are 3 types of players in our game." << endl << endl;

        cout << "1) Kenshi - Has--> High Health, Avg Heal, Low Base Damage, High Additional Damage ---:)" << endl;
        cout << "Special Ability- Attack Blocks(Takes 0 Damage Sometimes)" << endl << endl;

        cout << "2) Ermac  - Has--> Avg health, High Heal, Avg Base Damage, Avg Additional Damage ---" << endl;
        cout << "Special Ability- Huge Heal(Heals to higher HP!)" << endl << endl;

        cout << "3) Goro - Has Low Health, Very High Heal, High Base Damage, Very High Additional Damage." << endl;
        cout << "Special Ability(Depend on health) Rage Damage increases when close to death. High chances for critical hit!" << endl << endl;
    }

public:
    void DeclarePlayers(Player* player1, Player* player2)
    {
        cout << "\nPlayer 1 have chosen " << (int)player1->getPlayerType() << endl;
        cout << "Player 2 have chosen " << (int)player2->getPlayerType() << endl;
    }

    void GameStart() { cout << "~~~~~ Game Start~~~~~" << endl; }

public:
    void GameSecondPart(Player* player1, Player* player2)
    {
        GetPlayerHealths(player1, player2);
        GameLoopActive(player1, player2);
        NewGameMessage();
    }

private:
    void GameLoopActive(Player* player1, Player* player2)
    {
        while (player1->getPlayerHealth() > 0 && player2->getPlayerHealth() > 0)
        {
            cout << "\nPlayer 1 : Play your turn.\nPress H to heal or D to damage or S to special ability" << endl;
            char player1Choice; char player2Choice;
            do
            {
                cin >> player1Choice;
            } while (player1Choice != 'H' && player1Choice != 'D' && player1Choice != 'S');

            if (player1Choice == 'H')
            {
                if (player1->getPlayerHealth() < MAX_HEALTH)
                {
                    player1->IncreaseHealth();
                    GetPlayerHealths(player1, player2);
                }
                else
                {
                    cout << "Player has reached maximum health healing is wasted" << endl;
                }
            }

            else if (player1Choice == 'D')
            {
                int damage = player1->Attack();
                player2->DecreaseHealth(damage);
                GetPlayerHealths(player1, player2);
                if (player2->getPlayerHealth() <= 0)
                {
                    DisplayLoseText(2);
                    break;
                }
            }

            else if (player1Choice == 'S')
            {
                player1->SpecialAbility();
                if (player1->getPlayerHealth() <= 0)
                {
                    DisplayLoseText(1);
                    break;
                }
            }

            cout << "\nPlayer 2 : Play your turn.\nPress H to heal or D to damage or S to special ability" << endl;

            cin >> player2Choice;
            if (player2Choice == 'H')
            {
                if (player2->getPlayerHealth() < MAX_HEALTH)
                {
                    player2->IncreaseHealth();
                    GetPlayerHealths(player1, player2);
                }
                else
                {
                    cout << "Player has reached maximum health healing is wasted" << endl;
                }
            }

            else if (player2Choice == 'D')
            {
                int damage = player2->Attack();
                player1->DecreaseHealth(damage);
                GetPlayerHealths(player1, player2);
                if (player1->getPlayerHealth() <= 0)
                {
                    DisplayLoseText(1);
                    break;
                }
            }

            else if (player2Choice == 'S')
            {
                player2->SpecialAbility();
                if (player2->getPlayerHealth() <= 0)
                {
                    DisplayLoseText(1);
                    break;
                }
            }
        }
    }

    void GetPlayerHealths(Player* player1, Player* player2)
    {
        cout << "\nPlayer 1 health is: " << player1->getPlayerHealth() << endl;
        cout << "Player 2 health is: " << player2->getPlayerHealth() << endl;
    }

    void DisplayLoseText(int _playerNumber)
    {
        cout << "Player " << _playerNumber << " has lost";
    }

    void NewGameMessage()
    {
        char ch;
        do
        {
            cout << "\nThis battle is over. Do you want to play again? (Y/N)" << endl;
            cin >> ch;
        } while (ch != 'Y' && ch != 'N');

        if (ch == 'N')
        {
            exit(0);
        }
    }
};

void DisplayPlayerSelection(int playerCount)
{

    cout << "\nPlayer " << playerCount << " select your player" << endl;
    cout << "Press 1 for Kenshi" << endl;
    cout << "Press 2 for Ermac" << endl;
    cout << "Press 3 for Goro" << endl;
}

Player* Player_ObjectCreation(char playerNum)
{
    Player* player = NULL;
    switch (playerNum)
    {
    case '1':
        player = new Kenshi();
        break;
    case '2':
        player = new Ermac();
        break;
    case '3':
        player = new Goro();
        break;
    default:
        cout << "Please input the correct choice." << endl;
        break;
    }
    return player;
}

int main()
{
    GameLogic* gameLogic = new GameLogic();
    gameLogic->NecessaryInfo();
    char input1, input2;
    Player* player1;
    while (true)
    {
        DisplayPlayerSelection(1);
        cout << "Please enter your choice : ";
        cin >> input1;
        player1 = Player_ObjectCreation(input1);
        if (player1 != NULL)break;
    }
    Player* player2;
    while (true)
    {
        DisplayPlayerSelection(2);
        cout << "Please enter your choice : ";
        cin >> input2;
        player2 = Player_ObjectCreation(input2);
        if (player2 != NULL)break;
    }

    gameLogic->DeclarePlayers(player1, player2);

    gameLogic->GameSecondPart(player1, player2);
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
