/*
Name: Holy Combat
This will be a turn-based combat game.
The point of this game is to beat 3 rounds of enemies until you make it to the final boss.
The final boss will be 1 of 2 with a low chance of a secret boss appearing.
In this game you and your enemies will spawn with random weapons.
*/

#include<iostream>
#include<string>
#include<time.h>
#include<Windows.h>
#include<sstream>
#include<fstream>

using namespace std;

struct Player
{
	string player_Name = "Magi";

	int hp = 100;
	int mp = 100;
	int atk = 10;
	int level = 1;
	int speed = 5;
	int defense = 7;
	int mDef = 10;
	int mAtk = 10;
	int exp = 0;

	int max_hp = hp;
	int max_mp = mp;

	string weapon[5] = { "Sword", "Axe", "Lance", "Bow", "Tome" };
}player;

struct Enemies
{
	string name;
	int hp = 80;
	int mp = 50;
	int atk = 13;
	int level = 1;
	int speed = 3;
	int defense = 5;
	int mDef = 5;
	int exp_Gain = 10;

	int max_hp = hp;
	int max_mp = mp;

}enemy;

struct Boss
{
	string name;
	int hp = 300;
	int mp = 50;
	int atk = 20;
	int speed = 3;
	int defense = 18;
	int mDef = 18;
	int mAtk = 20;

	int max_hp = hp;
	int max_mp = mp;

}boss;

struct Melee
{
	Enemies base_stats;

	string enemy_name[3] = { "Knight", "Bandit", "Paladin" };
	int extra_HP = 5;
	string weapon[3] = { "Sword", "Axe", "Lance" };
}melee;

struct Ranged
{
	Enemies base_stats;

	string enemy_name[3] = { "Sniper", "Archer", "Archer Paladin" };
	int extra_spd = 5;
	string weapon[3] = { "Bow", "Short Bow", "Long Bow" };
}ranged;

struct Magic
{
	Enemies base_stats;

	string enemy_name[3] = { "Mage", "Arcmage", "Sage" };
	int mAtk = 10;
	string weapon[3] = { "Fire", "Wind", "Thunder" };
}magic;

struct Bosses
{
	Boss base_stats;

	string enemy_name[2] = { "The Former Hero", "The Ancient One" };
	int health_bars = 2;
	string weapon[2] = { "The Dark Pen", "Forbidden Tome" };
}boss_Name;

struct Secret_Boss
{
	Boss base_stats;

	string enemy_name = "The Holy Pen";
	int health_bars = 3;
	string weapon = "The First Pen";
}secret;


void if_exists(string HighScore);
void intro();
void see_Stats();
bool Enemy_stats(int chance, bool secret_Boss);
void User_stats();
void combat(int round, bool replay, bool secret_Boss);
bool playerAction(int num, bool dead, int round, bool secret_Boss);
bool meleeAction(bool dead);
bool rangedAction(bool dead);
bool magicAction(bool dead);
bool bossAction(bool dead, bool secret_Boss);
void levelUp();
bool gameOver(bool replay);
int inputCheck(string& uInput);
int inputCheckCombat(string& uInput);
int inputCheckGameOver(string& uInput);

bool defending = false;
bool enemyDefending = false;
int user_Weapon = 0;
int e_weapon = 0;

int main()
{
	bool replay = false;

	while (!(replay))
	{

		string option = " ";
		int num = 0, secret_chance = 0, round = 4;
		string HighScore = "HighScoreCombat.txt";
		bool secret_Boss = false;

		if_exists(HighScore);

		srand(time(NULL));

		user_Weapon = rand() % 5;
		secret_chance = rand() % 100 + 10;

		intro();

		see_Stats();

		secret_Boss = Enemy_stats(secret_chance, secret_Boss);

		for (int a = 0; a < round; a++)
		{
			cout << "\nHere comes the " << a + 1 << " round\n\n";

			system("pause");

			combat(a, replay, secret_Boss);

			system("cls");

			see_Stats();
		}

	}

	cout << "\nThanks for playing, come again!";

	cout << "\n\n";
	system("pause");

}

void if_exists(string HighScore)
{

	ifstream fileRef(HighScore);

	if (fileRef.is_open())
	{
		fileRef.close();
	}
	else
	{
		fileRef.close();

		//       createFile is a variable name , could be anything
		ofstream createFile(HighScore); //creates file
		createFile.close();
	}

	ofstream fullDelete(HighScore);

	if (fullDelete.is_open())
	{
		fullDelete.close();
	}
}

void intro()
{

	cout << "I welcome you, brave guardian Magi, to the Holy Combat!!!\n\n"
		<< "Your objective will be to defeat a wave of enemies that are after the Holy Pen.\n"
		<< "Your trial will be over when you defeat their boss.\n\n";

	system("pause");

	cout << "\nYour stats and weapons are randomly assigned, except for mp.\n\n";

	User_stats();

}

void see_Stats()
{

	cout << player.player_Name << "\nLevel: " << player.level << "\n\nHp: " << player.hp << "\nMp: " << player.mp << "\nAtk: " << player.atk <<
		"\nmAtk: " << player.mAtk << "\nDef: " << player.defense << "\nmDef: " << player.mDef << "\nSpd: " << player.speed <<
		"\nExp: " << player.exp << "\nWeapon: " << player.weapon[user_Weapon];

	cout << "\n\n";
	system("pause");

}

bool Enemy_stats(int chance, bool secret_Boss)
{

	//Knight stats
	melee.base_stats.name = "Melee";
	melee.base_stats.hp = rand() % 11 + 30 + melee.extra_HP; // Rango de 30 a 40
	melee.base_stats.max_hp = melee.base_stats.hp;
	melee.base_stats.atk = rand() % 11 + 20; //Rango de 20 a 30
	melee.base_stats.defense = rand() % 11 + 10; //Rango de 10 a 20
	melee.base_stats.mDef = rand() % 11 + 5; //Rango de 5 a 15
	melee.base_stats.speed = rand() % 11 + 5; //Rango de 5 a 15
	melee.base_stats.exp_Gain = rand() % 21 + 30; //Rango de 30 a 50
	melee.base_stats.level = 5;

	//Archer stats
	ranged.base_stats.name = "Ranged";
	ranged.base_stats.hp = rand() % 11 + 40; // Rango de 40 a 50
	ranged.base_stats.max_hp = ranged.base_stats.hp;
	ranged.base_stats.atk = rand() % 6 + 35; //Rango de 35 a 40
	ranged.base_stats.defense = rand() % 11 + 15; //Rango de 15 a 25
	ranged.base_stats.mDef = rand() % 11 + 15; //Rango de 15 a 25
	ranged.base_stats.speed = rand() % 11 + 15 + ranged.extra_spd; //Rango de 15 a 25
	ranged.base_stats.exp_Gain = rand() % 21 + 30; //Rango de 30 a 50
	ranged.base_stats.level = 10;

	//Mage stats
	magic.base_stats.name = "Magic";
	magic.base_stats.hp = rand() % 11 + 50; // Rango de 50 a 60
	magic.base_stats.max_hp = magic.base_stats.hp;
	magic.base_stats.mp = 30;
	magic.base_stats.atk = 0;
	magic.base_stats.defense = rand() % 6 + 20; //Rango de 20 a 25
	magic.base_stats.mDef = rand() % 6 + 30; //Rango de 30 a 35
	magic.base_stats.speed = rand() % 6 + 25; //Rango de 25 a 30
	magic.base_stats.exp_Gain = rand() % 21 + 30; //Rango de 30 a 50
	magic.base_stats.level = rand() % 20 + 1;
	magic.mAtk = rand() % 11 + 40; //Rango de 40 a 50 

	//Bosses
	if (chance >= 100)
	{
		//Secret Boss Stats
		secret.base_stats.name = "Secret Boss";
		secret.base_stats.hp = rand() % 11 + 60; // Rango de 60 a 70
		secret.base_stats.max_hp = secret.base_stats.hp;
		secret.base_stats.mp = 40;
		secret.base_stats.atk = 0;
		secret.base_stats.defense = rand() % 6 + 35; //Rango de 35 a 40
		secret.base_stats.mDef = rand() % 6 + 30; //Rango de 30 a 35
		secret.base_stats.mAtk = rand() % 11 + 60; //Rango de 60 a 70
		secret.base_stats.speed = rand() % 11 + 25; //Rango de 25 a 35
		secret.health_bars = 3;

		secret_Boss = true;
	}
	else
	{
		//Boss Stats
		boss.name = "Boss";
		boss.hp = rand() % 11 + 60; // Rango de 60 a 70
		boss.max_hp = boss.hp;
		boss.mp = 40;
		boss.atk = rand() % 11 + 40; //Rango de 40 a 50
		boss.defense = rand() % 6 + 35; //Rango de 30 a 35
		boss.mDef = rand() % 6 + 35; //Rango de 35 a 40
		boss.mAtk = rand() % 11 + 40; //Rango de 40 a 50
		boss.speed = rand() % 11 + 15; //Rango de 15 a 25
		boss_Name.health_bars = 2;

		secret_Boss = false;
	}

	return secret_Boss;

	cout << endl;
}

void User_stats()
{

	player.player_Name = "Magi";
	player.hp = rand() % 11 + 30; // Rango de 30 a 40
	player.max_hp = player.hp;
	player.atk = rand() % 11 + 20; //Rango de 20 a 30
	player.defense = rand() % 11 + 10; //Rango de 10 a 20
	player.mAtk = rand() % 11 + 20; //Rango de 20 a 30
	player.speed = rand() % 11 + 5; //Rango de 5 a 15
	player.exp = 0;
	player.level = 1;
	player.mDef = rand() % 11 + 10; //Rango de 10 a 20

}

void combat(int round, bool replay, bool secret_Boss)
{
	bool dead = false;
	string action = " ";
	int num = 0;
	int name = 0;

	//1 round
	if (round == 0)
	{
		name = rand() % 3;
		e_weapon = rand() % 3;

		//Melee enemy
		cout << "\n\n" << melee.enemy_name[name] << "\nLevel: " << melee.base_stats.level << "\n\nHp: " << melee.base_stats.hp << "\nAtk: " << melee.base_stats.atk <<
			"\nDef: " << melee.base_stats.defense << "\nmDef: " << melee.base_stats.mDef << "\nSpd: " << melee.base_stats.speed <<
			"\nExp: " << melee.base_stats.exp_Gain << "\nWeapon: " << melee.weapon[e_weapon];

		cout << "\n\n";
		system("pause");

		while (!(dead))
		{
			
			//Action menu
			cout << "Choose your action:\n" << "1)Attack \n2)Heal 20 hp (5 mp) \n3)Defend\n";
			getline(cin, action);

			num = inputCheckCombat(action);

			dead = playerAction(num, dead, round, secret_Boss);

			//Gaining exp
			if (dead)
			{
				player.exp += melee.base_stats.exp_Gain;

				dead = false;

				if (player.exp >= 30)
				{
					player.exp -= 30;

					levelUp();
				}

				return;
			}
			

			cout << "\n\nEnemy turn\n\n";

			dead = meleeAction(dead);

			if (dead)
			{
				cout << "\n\nYou lost!\nGame Over!\n";

				system("pause");

				gameOver(replay);
			}
		}
	}
	else if (round == 1) //Round 2
	{

		name = rand() % 3;
		e_weapon = rand() % 3;

		//Ranged enemy
		cout << "\n\n" << ranged.enemy_name[name] << "\nLevel: " << ranged.base_stats.level << "\n\nHp: " << ranged.base_stats.hp << "\nAtk: " << ranged.base_stats.atk <<
			"\nDef: " << ranged.base_stats.defense << "\nmDef: " << ranged.base_stats.mDef << "\nSpd: " << ranged.base_stats.speed <<
			"\nExp: " << ranged.base_stats.exp_Gain << "\nWeapon: " << ranged.weapon[e_weapon];

		cout << "\n\n";
		system("pause");

		while (!(dead))
		{

			//Action menu
			cout << "Choose your action:\n" << "1)Attack \n2)Heal 20 hp (5 mp) \n3)Defend\n";
			getline(cin, action);

			num = inputCheckCombat(action);

			dead = playerAction(num, dead, round, secret_Boss);

			//Gaining exp
			if (dead)
			{
				player.exp += ranged.base_stats.exp_Gain;

				dead = false;

				if (player.exp >= 30)
				{
					player.exp -= 30;

					levelUp();
				}

				return;
			}


			cout << "\n\nEnemy turn\n\n";

			dead = rangedAction(dead);

			if (dead)
			{
				cout << "\n\nYou lost!\nGame Over!\n";

				system("pause");

				gameOver(replay);
			}
		}

	}
	else if (round == 2) // Round 3
	{
		name = rand() % 3;
		e_weapon = rand() % 3;

		//Magic enemy
		cout << "\n\n" << magic.enemy_name[name] << "\nLevel: " << magic.base_stats.level << "\n\nHp: " << magic.base_stats.hp << 
			"\nMp: " << magic.base_stats.mp << "\nM.Atk: " << magic.mAtk << "\nDef: " << magic.base_stats.defense <<
			"\nmDef: " << magic.base_stats.mDef << "\nSpd: " << magic.base_stats.speed << "\nExp: " << magic.base_stats.exp_Gain << 
			"\nWeapon: " << magic.weapon[e_weapon];

		cout << "\n\n";
		system("pause");

		while (!(dead))
		{

			//Action menu
			cout << "Choose your action:\n" << "1)Attack \n2)Heal 20 hp (5 mp) \n3)Defend\n";
			getline(cin, action);

			num = inputCheckCombat(action);

			dead = playerAction(num, dead, round, secret_Boss);

			//Gaining exp
			if (dead)
			{
				player.exp += magic.base_stats.exp_Gain;

				dead = false;

				if (player.exp >= 30)
				{
					player.exp -= 30;

					levelUp();
				}

				return;
			}


			cout << "\n\nEnemy turn\n\n";

			dead = magicAction(dead);

			if (dead)
			{
				cout << "\n\nYou lost!\nGame Over!\n";

				system("pause");

				gameOver(replay);
			}
		}
	}
	else if (round == 3 && !(secret_Boss)) //Final round, normal boss
	{
		name = rand() % 2;
		e_weapon = rand() % 2;

		//Boss enemy
		cout << "\n\n" << boss_Name.enemy_name[name] << "\n\nHp: " << boss.hp << "\nMp: " << boss.mp << "\nAtk: " << boss.atk <<
			"\nM.Atk: " << boss.mAtk <<"\nDef: " << boss.defense << "\nmDef: " << boss.mDef << "\nSpd: " << boss.speed <<
			"\nWeapon: " << boss_Name.weapon[e_weapon];

		cout << "\n\n";
		system("pause");

		while (!(dead))
		{

			//Action menu
			cout << "Choose your action:\n" << "1)Attack \n2)Heal 20 hp (5 mp) \n3)Defend\n";
			getline(cin, action);

			num = inputCheckCombat(action);

			dead = playerAction(num, dead, round, secret_Boss);

			//Checking remaining health bars
			if (dead)
			{
				boss_Name.health_bars -= 1;

				cout << "\n\nYou took away 1 health bar of the boss.\nHealth bars: " << boss_Name.health_bars << "\n\n";

				if (!(boss_Name.health_bars == 0))
				{
					dead = false;

					boss.hp = boss.max_hp;
				}
			}

			//Results
			if (dead)
			{
				replay = true;
				dead = false;

				return;
			}


			cout << "\n\nEnemy turn\n\n";

			dead = bossAction(dead, secret_Boss);

			if (dead)
			{
				cout << "\n\nYou lost!\nGame Over!\n";

				system("pause");

				gameOver(replay);
			}
		}
	}
	else //Secret Boss
	{
		
		//Secret Boss enemy
		cout << "\n\n" << secret.enemy_name << "\n\nHp: " << secret.base_stats.hp << "\nMp: " << secret.base_stats.mp << "\nAtk: " << secret.base_stats.atk <<
			"\nM.Atk: " << secret.base_stats.mAtk << "\nDef: " << secret.base_stats.defense << "\nmDef: " << secret.base_stats.mDef << "\nSpd: " << secret.base_stats.speed <<
			"\nWeapon: " << secret.weapon;

		cout << "\n\n";
		system("pause");

		while (!(dead))
		{

			//Action menu
			cout << "Choose your action:\n" << "1)Attack \n2)Heal 20 hp (5 mp) \n3)Defend\n";
			getline(cin, action);

			num = inputCheckCombat(action);

			dead = playerAction(num, dead, round, secret_Boss);

			//Checking remaining health bars
			if (dead)
			{
				secret.health_bars -= 1;

				cout << "\n\nYou took away 1 health bar of the boss.\nHealth bars: " << secret.health_bars << "\n\n";

				if (!(secret.health_bars == 0))
				{
					dead = false;

					secret.base_stats.hp = secret.base_stats.max_hp;
				}
			}

			//Results
			if (dead)
			{
				replay = true;
				dead = false;

				return;
			}


			cout << "\n\nEnemy turn\n\n";

			dead = bossAction(dead, secret_Boss);

			if (dead)
			{
				cout << "\n\nYou lost!\nGame Over!\n";

				system("pause");

				gameOver(replay);
			}
		}
	}

}

bool playerAction(int num, bool dead, int round, bool secret_Boss)
{
	int damage = 0, heal = 20, crit = 0, player_crit = 0;

	switch (num)
	{
	case 1: //Attacking

		crit = rand() % 101;
		player_crit = rand() % 51;

		//crit chance
		if (player_crit >= crit)
		{
			if (round == 0) //Using melee stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - melee.base_stats.mDef;
				}
				else
				{
					damage = player.atk - melee.base_stats.defense;
				}
			}
			else if (round == 1) //Using ranged stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - ranged.base_stats.mDef;
				}
				else
				{
					damage = player.atk - ranged.base_stats.defense;
				}
			}
			else if (round == 2) //Using magic stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - magic.base_stats.mDef;
				}
				else
				{
					damage = player.atk - magic.base_stats.defense;
				}
			}
			else if (round == 3 && !(secret_Boss)) //Using boss stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - boss.mDef;
				}
				else
				{
					damage = player.atk - boss.defense;
				}
			}
			else //Using secret boss stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - secret.base_stats.mDef;
				}
				else
				{
					damage = player.atk - secret.base_stats.defense;
				}
			}

			if (damage < 0)
			{
				damage = 0;
			}

			damage *= 1.5;

			cout << "\n\nCritical hit!\n\n";
		}
		else //No crit
		{
			if (round == 0) //Using melee stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - melee.base_stats.mDef;
				}
				else
				{
					damage = player.atk - melee.base_stats.defense;
				}
			}
			else if (round == 1) //Using ranged stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - ranged.base_stats.mDef;
				}
				else
				{
					damage = player.atk - ranged.base_stats.defense;
				}
			}
			else if (round == 2) //Using magic stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - magic.base_stats.mDef;
				}
				else
				{
					damage = player.atk - magic.base_stats.defense;
				}
			}
			else if (round == 3 && !(secret_Boss)) //Using boss stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - boss.mDef;
				}
				else
				{
					damage = player.atk - boss.defense;
				}
			}
			else //Using secret boss stats
			{
				if (user_Weapon == 4)
				{
					damage = player.mAtk - secret.base_stats.mDef;
				}
				else
				{
					damage = player.atk - secret.base_stats.defense;
				}
			}
			
		}

		if (enemyDefending)
		{
			damage = damage / 2;
		}

		if (damage < 0)
		{
			damage = 1;
		}

		//Applying damage
		if (round == 0) //Using melee stats
		{
			melee.base_stats.hp = melee.base_stats.hp - damage;
		}
		else if (round == 1) //Using ranged stats
		{
			ranged.base_stats.hp = ranged.base_stats.hp - damage;
		}
		else if (round == 2) //Using magic stats
		{
			magic.base_stats.hp = magic.base_stats.hp - damage;
		}
		else if (round == 3 && !(secret_Boss)) //Using boss stats
		{
			boss.hp = boss.hp - damage;
		}
		else //Using secret boss stats
		{
			secret.base_stats.hp = secret.base_stats.hp - damage;
		}

		cout << "\n\nYou dealt " << damage << " damage\n\n";

		//Printing health
		if (round == 0) //Using melee stats
		{
			cout << "Enemy hp: " << melee.base_stats.max_hp << " / " << melee.base_stats.hp << "\n\n";
		}
		else if (round == 1) //Using ranged stats
		{
			cout << "Enemy hp: " << ranged.base_stats.max_hp << " / " << ranged.base_stats.hp << "\n\n";
		}
		else if (round == 2) //Using magic stats
		{
			cout << "Enemy hp: " << magic.base_stats.max_hp << " / " << magic.base_stats.hp << "\n\n";
		}
		else if (round == 3 && !(secret_Boss)) //Using boss stats
		{
			cout << "Enemy hp: " << boss.max_hp << " / " << boss.hp << "\n\n";
		}
		else //Using secret boss stats
		{
			cout << "Enemy hp: " << secret.base_stats.max_hp << " / " << secret.base_stats.hp << "\n\n";
		}

		system("pause");

		//Checking if hp 0
		if (round == 0) //Using melee stats
		{
			
			if (melee.base_stats.hp <= 0)
			{
				cout << "\n\nEnemy defeated\n\n";

				system("pause");

				dead = true;
			}
		}
		else if (round == 1) //Using ranged stats
		{
			
			if (ranged.base_stats.hp <= 0)
			{
				cout << "\n\nEnemy defeated\n\n";

				system("pause");

				dead = true;
			}
		}
		else if (round == 2) //Using magic stats
		{
			
			if (magic.base_stats.hp <= 0)
			{
				cout << "\n\nEnemy defeated\n\n";

				system("pause");

				dead = true;
			}
		}
		else if (round == 3 && !(secret_Boss)) //Using boss stats
		{
			
			if (boss.hp <= 0)
			{
				cout << "\n\nEnemy defeated???\n\n";

				system("pause");

				dead = true;
			}
		}
		else //Using secret boss stats
		{
			
			if (secret.base_stats.hp <= 0)
			{
				cout << "\n\nEnemy defeated???\n\n";

				system("pause");

				dead = true;
			}
		}

		break;

	case 2: //Healing

		//skip turn if at 0 mp
		if (player.mp <= 0)
		{
			cout << "\n\nNot enough mp, skipping turn.\n\n";

			system("Pause");

			break;
		}
		else
		{
			//skip turn if at full hp
			if (player.hp >= player.max_hp)
			{
				cout << "\n\nAlready have max hp or more. Skipping turn\n\n";

				system("Pause");

				break;
			}
			else
			{
				player.mp = player.mp - 5;

				player.hp = player.hp + heal;

				cout << "\n\nHp: " << player.max_hp << " / " << player.hp << "\n\n";
				cout << "Mp: " << player.max_mp << " / " << player.mp << "\n\n";

				system("pause");
			}
		}

		break;

	case 3: // defend

		defending = true;

		cout << "\n\nYou assume a defensive stance.\n\n";

		system("pause");
			
		break;

	default: //If it enters here it's a bug

		cout << "\n\nThis is a bug\n\n";

		system("pause");
	}

	enemyDefending = false;

	return dead;

}

bool meleeAction(bool dead)
{
	int action = 0, damage = 0, crit = 0, enemy_crit = 0;

	action = rand() % 2 + 1;
	action = rand() % 2 + 1;

	switch (action)
	{
	case 1: //Attacking 

		crit = rand() % 101;
		enemy_crit = rand() % 51;

		//crit chance
		if (enemy_crit >= crit)
		{
			damage = melee.base_stats.atk - player.defense;

			if (damage < 0)
			{
				damage = 0;
			}

			damage *= 1.5;

			cout << "\n\nCritical hit!\n\n";
		}
		else
		{
			damage = melee.base_stats.atk - player.defense;
		}

		if (defending)
		{
			damage = damage / 2;
		}

		if (damage < 0)
		{
			damage = 1;
		}

		player.hp -= damage;

		cout << "\n\nEnemy dealt " << damage << " damage\n\n";

		cout << "Hp: " << player.max_hp << " / " << player.hp << "\n\n";

		system("pause");

		//Checking if hp 0
		if (player.hp <= 0)
		{
			cout << "\n\nYour Hp hit 0!\n\n";

			system("pause");

			dead = true;
		}

		break;

	case 2: //defending

		enemyDefending = true;

		cout << "\n\nThe enemy assumes a defensive stance.\n\n";

		system("pause");

		break;

	default: // If enter, it's a bug

		cout << "\n\nThis is a bug\n\n";
	}

	defending = false;

	return dead;
}

bool rangedAction(bool dead)
{
	int action = 0, damage = 0, crit = 0, enemy_crit = 0;

	action = rand() % 2 + 1;
	action = rand() % 2 + 1;

	switch (action)
	{
	case 1: //Attacking 

		crit = rand() % 101;
		enemy_crit = rand() % 71;

		//crit chance
		if (enemy_crit >= crit)
		{
			damage = ranged.base_stats.atk - player.defense;

			if (damage < 0)
			{
				damage = 0;
			}

			damage *= 1.5;

			cout << "\n\nCritical hit!\n\n";
		}
		else
		{
			damage = ranged.base_stats.atk - player.defense;
		}

		if (defending)
		{
			damage = damage / 2;
		}

		if (damage < 0)
		{
			damage = 1;
		}

		player.hp -= damage;

		cout << "\n\nEnemy dealt " << damage << " damage\n\n";

		cout << "Hp: " << player.max_hp << " / " << player.hp << "\n\n";

		system("pause");

		//Checking if hp 0
		if (player.hp <= 0)
		{
			cout << "\n\nYour Hp hit 0!\n\n";

			system("pause");

			dead = true;
		}

		break;

	case 2: //defending

		enemyDefending = true;

		cout << "\n\nThe enemy assumes a defensive stance.\n\n";

		system("pause");

		break;

	default: // If enter, it's a bug

		cout << "\n\nThis is a bug\n\n";
	}

	defending = false;

	return dead;
}

bool magicAction(bool dead)
{
	int action = 0, damage = 0, crit = 0, enemy_crit = 0, heal = 20;

	action = rand() % 3 + 1;
	action = rand() % 3 + 1;

	switch (action)
	{
	case 1: //Attacking 

		crit = rand() % 101;
		enemy_crit = rand() % 51;

		//crit chance
		if (enemy_crit >= crit)
		{
			damage = magic.mAtk - player.mDef;

			if (damage < 0)
			{
				damage = 0;
			}

			damage *= 1.5;

			cout << "\n\nCritical hit!\n\n";
		}
		else
		{
			damage = magic.mAtk - player.mDef;
		}

		if (defending)
		{
			damage = damage / 2;
		}

		if (damage < 0)
		{
			damage = 1;
		}

		player.hp -= damage;

		cout << "\n\nEnemy dealt " << damage << " damage\n\n";

		cout << "Hp: " << player.max_hp << " / " << player.hp << "\n\n";

		system("pause");

		//Checking if hp 0
		if (player.hp <= 0)
		{
			cout << "\n\nYour Hp hit 0!\n\n";

			system("pause");

			dead = true;
		}

		break;

	case 2: //Healing

		//skip turn if at 0 mp
		if (magic.base_stats.mp <= 0)
		{
			cout << "\n\nNot enough mp, skipping turn.\n\n";

			system("Pause");

			break;
		}
		else
		{
			//skip turn if at full hp
			if (magic.base_stats.hp >= magic.base_stats.max_hp)
			{
				cout << "\n\nAlready have max hp or more. Skipping turn\n\n";

				system("Pause");

				break;
			}
			else
			{
				magic.base_stats.mp = magic.base_stats.mp - 5;

				magic.base_stats.hp = magic.base_stats.hp + heal;

				cout << "\n\nHp: " << magic.base_stats.max_hp << " / " << magic.base_stats.hp << "\n\n";
				cout << "Mp: " << magic.base_stats.max_mp << " / " << magic.base_stats.mp << "\n\n";

				system("pause");
			}
		}

		break;

	case 3: //defending

		enemyDefending = true;

		cout << "\n\nThe enemy assumes a defensive stance.\n\n";

		system("pause");

		break;

	default: // If enter, it's a bug

		cout << "\n\nThis is a bug\n\n";
	}

	defending = false;

	return dead;
}

bool bossAction(bool dead, bool secret_Boss)
{
	int action = 0, damage = 0, crit = 0, enemy_crit = 0, heal = 20;

	action = rand() % 3 + 1;
	action = rand() % 3 + 1;

	switch (action)
	{
	case 1: //Attacking 

		crit = rand() % 101;
		enemy_crit = rand() % 101;

		//crit chance
		if (enemy_crit >= crit)
		{
			if (secret_Boss)
			{
				damage = secret.base_stats.mAtk - player.mDef;
			}
			else
			{
				if (e_weapon == 1)
				{
					damage = boss.mAtk - player.mDef;
				}
				else
				{
					damage = boss.atk - player.defense;
				}
			}

			if (damage < 0)
			{
				damage = 0;
			}

			damage *= 1.5;

			cout << "\n\nCritical hit!\n\n";
		}
		else
		{
			if (secret_Boss)
			{
				damage = secret.base_stats.mAtk - player.mDef;
			}
			else
			{
				if (e_weapon == 1)
				{
					damage = boss.mAtk - player.mDef;
				}
				else
				{
					damage = boss.atk - player.defense;
				}
			}
		}

		if (defending)
		{
			damage = damage / 2;
		}

		if (damage < 0)
		{
			damage = 1;
		}

		player.hp -= damage;

		cout << "\n\nEnemy dealt " << damage << " damage\n\n";

		cout << "Hp: " << player.max_hp << " / " << player.hp << "\n\n";

		system("pause");

		//Checking if hp 0
		if (player.hp <= 0)
		{
			cout << "\n\nYour Hp hit 0!\n\n";

			system("pause");

			dead = true;
		}

		break;

	case 2: //Healing

		if (secret_Boss)
		{
			//skip turn if at 0 mp
			if (secret.base_stats.mp <= 0)
			{
				cout << "\n\nNot enough mp, skipping turn.\n\n";

				system("Pause");

				break;
			}
			else
			{
				//skip turn if at full hp
				if (secret.base_stats.hp >= secret.base_stats.max_hp)
				{
					cout << "\n\nAlready have max hp or more. Skipping turn\n\n";

					system("Pause");

					break;
				}
				else
				{
					secret.base_stats.mp = secret.base_stats.mp - 5;

					secret.base_stats.hp = secret.base_stats.hp + heal;

					cout << "\n\nHp: " << secret.base_stats.max_hp << " / " << secret.base_stats.hp << "\n\n";
					cout << "Mp: " << secret.base_stats.max_mp << " / " << secret.base_stats.mp << "\n\n";

					system("pause");
				}
			}
		}
		else
		{
			//skip turn if at 0 mp
			if (boss.mp <= 0)
			{
				cout << "\n\nNot enough mp, skipping turn.\n\n";

				system("Pause");

				break;
			}
			else
			{
				//skip turn if at full hp
				if (boss.hp >= boss.max_hp)
				{
					cout << "\n\nAlready have max hp or more. Skipping turn\n\n";

					system("Pause");

					break;
				}
				else
				{
					boss.mp = boss.mp - 5;

					boss.hp = boss.hp + heal;

					cout << "\n\nHp: " << boss.max_hp << " / " << boss.hp << "\n\n";
					cout << "Mp: " << boss.max_mp << " / " << boss.mp << "\n\n";

					system("pause");
				}
			}
		}

		break;

	case 3: //defending

		enemyDefending = true;

		cout << "\n\nThe enemy assumes a defensive stance.\n\n";

		system("pause");

		break;

	default: // If enter, it's a bug

		cout << "\n\nThis is a bug\n\n";
	}

	defending = false;

	return dead;
}

void levelUp()
{
	int newHP = rand() % 11 + 5;

	cout << "\n\nLevel Up!\n\n" << "You are now level " << player.level + 1 << "!\n\n" << "Old Stats:\n";

	//Old stats
	cout << player.player_Name << "\nLevel: " << player.level << "\n\nHp: " << player.hp << "\nMp: " << player.mp << "\nAtk: " << player.atk <<
		"\nmAtk: " << player.mAtk << "\nDef: " << player.defense << "\nmDef: " << player.mDef << "\nSpd: " << player.speed <<
		"\nExp: " << player.exp << "\n\n";

	system("Pause");

	//Add to stats
	player.level += 1;
	player.hp += newHP;
	player.atk += rand() % 11 + 5;
	player.mAtk += rand() % 11 + 5;
	player.defense += rand() % 11 + 5;
	player.mDef += rand() % 11 + 5;
	player.speed += rand() % 11 + 5;

	player.max_hp += newHP;

	//New stats
	cout << "New Stats:\n" << player.player_Name << "\nLevel: " << player.level << "\n\nHp: " << player.max_hp << "\nMp: " << player.mp << "\nAtk: " << player.atk <<
		"\nmAtk: " << player.mAtk << "\nDef: " << player.defense << "\nmDef: " << player.mDef << "\nSpd: " << player.speed <<
		"\nExp: " << player.exp;

	system("Pause");

}

bool gameOver(bool replay)
{
	string uInput = "";
	int num = 0;

	system("cls");

	cout << "Would you like to play again? (1 = yes / 2 = no)\n";
	getline(cin, uInput);

	num = inputCheckGameOver(uInput);

	if (num == 1)
	{
		cout << "\n\nStarting over again...\n\n";

		system("pause");
		system("cls");

		replay = true;

		return replay;
	}
	else
	{
		cout << "\n\nThanks for playing, come again!!!\n\n";

		system("pause");

		system("exit");
	}

}

int inputCheck(string& uInput)
{
	int number = 0;
	string nums = "1234567890";

	while (uInput.find_first_not_of(nums) != -1 || uInput.empty())
	{
		cout << "\nNot a number\nTry again - ";
		getline(cin, uInput);

		cout << "\n";
	}

	stringstream(uInput) >> number;

	return number;
}

int inputCheckCombat(string& uInput)
{
	int number = 0;
	string nums = "123";

	while (uInput.find_first_not_of(nums) != -1 || uInput.empty())
	{
		cout << "\nNot the correct number\nTry again - ";
		getline(cin, uInput);

		cout << "\n";
	}

	stringstream(uInput) >> number;

	return number;
}

int inputCheckGameOver(string& uInput)
{
	int number = 0;
	string nums = "12";

	while (uInput.find_first_not_of(nums) != -1 || uInput.empty())
	{
		cout << "\nNot the correct number\nTry again - ";
		getline(cin, uInput);

		cout << "\n";
	}

	stringstream(uInput) >> number;

	return number;
}
