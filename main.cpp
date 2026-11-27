#include "Header.h"

int main()
{
    Africa africa;
    NorthAmerica northAmerica;

    Continent* continents[MAX_CONTINENTS] 
    {
        &africa,
        &northAmerica
    };

    AnimalWorld world(continents, MAX_CONTINENTS);

    world.MealsHerbivores();
    world.NutritionCarnivores();

    return 0;
}