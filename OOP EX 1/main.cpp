#include<iostream>
using namespace std;

class Character {
protected:
	string name;
	int health, level;

public:
	~Character() {
		cout << "Cleaning Up Memory" << endl;
	}

	Character(string n, int h, int l) {
		name = n; health = h; level = l;
	}

	virtual void attack() {
		cout << name << "Performs a basic attack!" << endl;
	}
	 
	virtual void displayStats() {
		cout << "Player Name: " << name << endl;
		cout << "Player Level: " << level << endl;
		cout << "Current Health: " << health << endl;
	}

	void takeDamage(int amount) {
		health -= amount;
		if (health < 0) health = 0;
		cout << name << " takes " << amount << " damage! Health " << health << endl;
	}

	bool isAlive() {
		return health != 0;
	}
	string getName() { return name; }
};

class Warrior : public Character {
protected:
	int stamina, armor;

public:
	Warrior(string n, int h, int l, int s, int a) : Character(n, h, l), stamina(s), armor(a) {}

	void displayStats() override {
		Character::displayStats();
		cout << "Warrior Stamina: " << stamina << endl;
		cout << "Warrior Armor: " << armor << endl;
	}

	void attack() override {
		cout << name << " Warrior attacking for " << (20 + stamina) << " damage!" << endl;
	}

	void shield() {
		armor *= 2;
		cout << "Warrior rais his shield Armor increased temporarily" << endl;
	}
};

class Mage : public Character {
protected:
	int spell_Power;
	double mana;

public:
	Mage(string n, int h, int l, double m, int s) : Character(n, h, l), mana(m), spell_Power(s) {}

	void displayStats() override {
		Character::displayStats();
		cout << "Mage Mana: " << mana << endl;
		cout << "Mage Spell Power: " << spell_Power << endl;
	}

	void attack() override {
		cout << name << " Mage attacking for " << (mana + spell_Power) << " damage!" << endl;
	}

	void castFireball() {
		mana /= 2;
		cout << "Mage attacking with fire ball! " << (mana + spell_Power) << " damage!" << endl;
	}

	void meditate() {
		mana += 15;
		cout << "Restoring mana! " << mana << " increased!" << endl;
	}
};

class Rogue : public Character {
protected:
	int agility;
	double critical_Chance;
public:
	Rogue(string n, int h, int l, int a, double c) : Character(n,h,l), agility(a), critical_Chance(c) {}

	void displayStats() override {
		Character::displayStats();
		cout << "Rogue Agility: %" << agility << endl;
		cout << "Rogue Critical Chance: %" << critical_Chance << endl;
	}

	void attack() override {
		cout << name << " Rogue attacking for " << critical_Chance + (critical_Chance * 0.25) << " damage!" << endl;
	}

	void stealth() {
		agility += 10;
		cout << "Increasing speed for stealth attack %" << agility << " increased!" << endl;
	}
	void backstab() {
		critical_Chance += 20;
		cout << "Increasing critical chance! " << critical_Chance << " increased!" << endl;
	}
};

class Berserker : public Warrior {
private:
	int rage;

public:
	Berserker(string n, int h, int l, int s, int a) : Warrior( n,  h,  l,  s, a), rage(0) {}

	void attack() override {
		rage += 10;
		int dmg = (20 + stamina) + rage;
		cout << name << " Warrior attacking in rage for " << dmg << " damage!" << " Rage! " << rage << endl;
	}
	void displayStats() override {
		Warrior::displayStats();
		cout << "Rage: " << rage << endl;
	}

	void berserkMode() {
		cout << name << " enters BERSERK MODE! Damage doubled, defense halved!" << endl;
		armor /= 2;
		rage += 10;
	}
};

class Necromancer : public Mage {
private:
	int minions;

public:
	Necromancer(string n, int h, int l, double m, int s) : Mage(n, h, l, m, s), minions(0) {}

	void summonUndead() {
		minions += 3;
		cout << "Necromancer minions: " << minions << " Enter battle!" << endl;
	}
	void displayStats() override {
		Mage::displayStats();
		cout << "Minions: " << minions << endl;
	}
	void darkBlast() {
		cout << "Necromancer dark blast attack!"<< endl;
		mana /= 2;
	}
};

void combat(Character* player1, Character* player2) {
	cout << endl;
	cout << "--------------------------------\n";
	cout << "Enter Battle" << endl;
	cout << "--------------------------------\n";
	cout << endl;
	while (player1->isAlive() && player2->isAlive()) {
		player1->attack();
		player2->takeDamage(20);

		if (!player2->isAlive()) {
			cout << player2->getName() << " has been defeated" << endl;
			break;
		}

		swap(player1, player2);
	}
}

int main() {
	Character* players[3];
	players[0] = new Warrior("Thorin", 150, 5, 50, 30);
	players[1] = new Berserker("Ragnar", 180, 7, 60, 20);
	players[2] = new Mage("Gandalf", 100, 6, 120, 80);

	players[0]->displayStats();
	players[1]->displayStats();
	players[2]->displayStats();

	combat(players[0], players[1]);

	for (int i = 0; i < 3; i++) {
		delete players[i];
	}
	return 0;
}