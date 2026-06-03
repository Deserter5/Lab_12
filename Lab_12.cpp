#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Observer {
public:
    virtual void update(string message) = 0;
};

class Logger : public Observer {
private:
    static Logger* instance;
    Logger() {}

public:
    static Logger* getInstance() {
        if (instance == nullptr) {
            instance = new Logger();
        }
        return instance;
    }

    void log(string message) {
        cout << "[Logger] " << message << endl;
    }

    void update(string message) override {
        log("Notification: " + message);
    }
};

Logger* Logger::instance = nullptr;

class HUD : public Observer {
public:
    void update(string message) override {
        cout << "[HUD] Interface updated: " << message << endl;
    }
};

class Subject {
private:
    vector<Observer*> observers;

public:
    void addObserver(Observer* obs) {
        observers.push_back(obs);
    }

    void notify(string message) {
        for (int i = 0; i < observers.size(); i++) {
            observers[i]->update(message);
        }
    }
};

class AttackStrategy {
public:
    virtual void executeAttack() = 0;
};

class MeleeAttack : public AttackStrategy {
public:
    void executeAttack() override {
        cout << "performs a melee attack!" << endl;
    }
};

class MagicAttack : public AttackStrategy {
public:
    void executeAttack() override {
        cout << "casts a magic attack!" << endl;
    }
};

class Character : public Subject {
protected:
    string type;
    AttackStrategy* strategy;

public:
    Character(string t) {
        type = t;
        strategy = nullptr;
    }

    void setAttackStrategy(AttackStrategy* newStrategy) {
        strategy = newStrategy;
    }

    void attack() {
        if (strategy != nullptr) {
            cout << type << " ";
            strategy->executeAttack();
            notify(type + " performed an attack.");
        }
    }

    void changeState(string state) {
        string message = type + " changed state to: " + state;
        Logger::getInstance()->log(message);
        notify(message);
    }
};

class Warrior : public Character {
public:
    Warrior() : Character("Warrior") {}
};

class Mage : public Character {
public:
    Mage() : Character("Mage") {}
};

class CharacterFactory {
public:
    Character* createCharacter(string type) {
        if (type == "Warrior") {
            return new Warrior();
        }
        else if (type == "Mage") {
            return new Mage();
        }
        return nullptr;
    }
};

int main() {
    Logger* logger = Logger::getInstance();
    logger->log("Game started");

    CharacterFactory factory;
    Character* warrior = factory.createCharacter("Warrior");
    Character* mage = factory.createCharacter("Mage");

    HUD hud;

    warrior->addObserver(&hud);
    warrior->addObserver(logger);

    mage->addObserver(&hud);
    mage->addObserver(logger);

    MeleeAttack melee;
    MagicAttack magic;

    warrior->setAttackStrategy(&melee);
    mage->setAttackStrategy(&magic);

    warrior->changeState("Ready for battle");
    warrior->attack();

    cout << "-----------------------" << endl;

    mage->changeState("Concentrating mana");
    mage->attack();

    cout << "-----------------------" << endl;

    warrior->setAttackStrategy(&magic);
    warrior->attack();

    return 0;
}