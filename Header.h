#pragma once
#include <iostream>
using namespace std;


const int MAX_CONTINENTS = 2;

class Animal
{
protected:
    string name;
    bool life;
    Animal(const string& animalName) : name(animalName), life(true)  {}
public:
    virtual ~Animal() = default;
    string GetName() const
    {
        return name;
    }
    bool IsAlive() const
    {
        return life;
    }
    void Die()
    {
        life = false;
    }
};

// Абстрактный травоядного
class Herbivore : public Animal
{
protected:
    int weight;
    Herbivore(const string& animalName, int animalWeight) : Animal(animalName), weight(animalWeight){}

public:
    int GetWeight() const
    {
        return weight;
    }
    virtual void EatGrass() = 0;
};
// Антилопа гну
class Wildebeest : public Herbivore
{
public:
    Wildebeest() : Herbivore("Антилопа гну", 40){}
    void EatGrass() override
    {
        if (life)
        {
            weight += 10;
            cout << name << " ест траву. Вес: " << weight << endl;
        }
        else
        {
            cout << name << " погибла и не может есть." << endl;
        }
    }
};
// Бизон
class Bison : public Herbivore
{
public:
    Bison() : Herbivore("Бизон", 50){}
    void EatGrass() override
    {
        if (life)
        {
            weight += 10;
            cout << name << " ест траву. Вес: " << weight << endl;
        }
        else
        {
            cout << name << " погиб и не может есть." << endl;
        }
    }
};

// Абстрактный хищника
class Carnivore : public Animal
{
protected:
    int power;
    Carnivore(const string& animalName, int animalPower) : Animal(animalName), power(animalPower){}
public:
    int GetPower() const
    {
        return power;
    }
    virtual void Eat(Herbivore* herbivore) = 0;
};
// Лев
class Lion : public Carnivore
{
public:
    Lion()
        : Carnivore("Лев", 50){}
    void Eat(Herbivore* herbivore) override
    {
        if (!life || herbivore == nullptr || !herbivore->IsAlive())
            return;

        cout << name << " охотится на " << herbivore->GetName() << ". ";
        if (power > herbivore->GetWeight())
        {
            power += 10;
            herbivore->Die();

            cout << "Охота успешна. Сила льва: " << power << endl;
        }
        else if (power < herbivore->GetWeight())
        {
            power -= 10;
            cout << "Добыча оказалась сильнее. Сила льва: " << power << endl;
        }
        else
        {
            cout << "Силы равны. Сила льва не изменилась: " << power << endl;
        }
    }
};

// Волк
class Wolf : public Carnivore
{
public:
    Wolf() : Carnivore("Волк", 45){}
    void Eat(Herbivore* herbivore) override
    {
        if (!life || herbivore == nullptr || !herbivore->IsAlive())
            return;
        cout << name << " охотится на " << herbivore->GetName() << ". ";
        if (power > herbivore->GetWeight())
        {
            power += 10;
            herbivore->Die();
            cout << "Охота успешна. Сила волка: " << power << endl;
        }
        else if (power < herbivore->GetWeight())
        {
            power -= 10;
            cout << "Добыча оказалась сильнее. Сила волка: " << power << endl;
        }
        else
        {
            cout << "Силы равны. Сила волка не изменилась: " << power << endl;
        }
    }
};

// Абстрактный континента
class Continent
{
protected:
    string name;

    Continent(const string& continentName) : name(continentName){}

public:
    virtual ~Continent() = default;
    string GetName() const
    {
        return name;
    }
    virtual unique_ptr<Herbivore> CreateHerbivore() const = 0;
    virtual unique_ptr<Carnivore> CreateCarnivore() const = 0;
};

// Африка 
class Africa : public Continent
{
public:
    Africa() : Continent("Африка"){}
    unique_ptr<Herbivore> CreateHerbivore() const override
    {
        return make_unique<Wildebeest>();
    }
    unique_ptr<Carnivore> CreateCarnivore() const override
    {
        return make_unique<Lion>();
    }
};

// Северная Америка 
class NorthAmerica : public Continent
{
public:
    NorthAmerica() : Continent("Северная Америка"){}

    unique_ptr<Herbivore> CreateHerbivore() const override
    {
        return make_unique<Bison>();
    }

    unique_ptr<Carnivore> CreateCarnivore() const override
    {
        return make_unique<Wolf>();
    }
};

// управлять животным миром
class AnimalWorld
{
private:
    unique_ptr<Herbivore> herbivores[MAX_CONTINENTS];
    unique_ptr<Carnivore> carnivores[MAX_CONTINENTS];
    string continentNames[MAX_CONTINENTS];
    int continentCount;

public:
    AnimalWorld(Continent* continents[], int count)
        : continentCount(0)
    {
        for (int i = 0; i < count && i < MAX_CONTINENTS; ++i)
        {
            if (continents[i] != nullptr)
            {
                herbivores[continentCount] = continents[i]->CreateHerbivore();
                carnivores[continentCount] = continents[i]->CreateCarnivore();
                continentNames[continentCount] = continents[i]->GetName();
                ++continentCount;
            }
        }
    }

    // кормление травоядных
    void MealsHerbivores()
    {
        cout << "\nКормление травоядных: " << endl;

        for (int i = 0; i < continentCount; ++i)
        {
            cout << continentNames[i] << ": ";
            herbivores[i]->EatGrass();
        }
    }

    // Отправляет хищников охотиться на травоядных
    void NutritionCarnivores()
    {
        cout << "\nОхота хищников: " << endl;

        for (int i = 0; i < continentCount; ++i)
        {
            cout << continentNames[i] << ": ";
            carnivores[i]->Eat(herbivores[i].get());
        }
    }
};