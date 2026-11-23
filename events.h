#ifndef EVENTS_H
#define EVENTS_H

#include "entities.h"

void spellShrine();
void monestary();
void shop(string name, vector<Item> wares, string color);
void chest(Item key, vector<Item> loot, string rarityColor);

#endif