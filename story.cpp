#include "defs.h"
#include "entities.h"
#include "ui.h"
#include "combat.h"

vector<string> questNames = {"Enter Linaura", "Corvin Ash", "Attack on Blackbane"};

// Enemy Groups for the story
vector<Enemy> fangwolfPack = { fangwolf, fangwolf, fangwolf };
vector<Enemy> banditGroup = { bandit, bandit, bandit };

bool questTakeItems(Item itemToTake, int amount);

void quest_Template() {
    while(progress == 1){
        static int part = 1;
        char option = options();
        if (option == '1'){
            switch (part){
            case 1: { 
                
            break;}

            case 2:{

            break;}

            default: break;
            }
        }
    }
    location++;
}

void quest1_EnterMillmore() {
    while(progress == 1){
        static int part = 1;
        char option = options();
        if (option == '1'){
            switch (part){
            case 1: { // Meet the doctor then fight the monster
                narrationBox(SANDY, "NAR_1");
                dialougeBox("Mysterious Man", ICEBLUE, "DOCTOR_1", true);
                int reply1 = reply({"Who are you?", "Where am I?"});

                if (reply1 == 1) dialougeBox("War Surgeon Haney", ICEBLUE, "DOCTOR_2a");
                if (reply1 == 2) dialougeBox("War Surgeon Haney", ICEBLUE, "DOCTOR_2b");

                dialougeBox("War Surgeon Haney", ICEBLUE, "DOCTOR_3");
                if (encounter(outskirts, true, true, 0) == 2 ) part++;
            break;}

            case 2: // Speak with the doctor after the fight
                dialougeBox("War Surgeon Haney", ICEBLUE, "DOCTOR_4");
                dialougeBox("War Surgeon Haney", ICEBLUE, "DOCTOR_5");
                addItem(healingPotion);
                progress++;
            break;

            default:
                break;
            }
        }
    }
    location++;
    unlockedAreas.push_back(2);
}

void quest2_MeetCorvin() {
    while(progress == 2){
        static int part = 1;
        char option = options();
        if (option == '1'){
            switch (part){
            case 1:{ // before meeting Corvin
                narrationBox(GOLD, "NAR_2");
                dialougeBox("Civilain", GRAY, "CIVILIAN_1", true);
                int reply1 = reply({"I'm looking for a man named Corvin Ash."});
                dialougeBox("Civilain", GRAY, "CIVILIAN_2");
                dialougeBox("Civilain", GRAY, "CIVILIAN_3a", true);
                int reply2 = reply({"Alright, ill do it.", ITALIC "Threaten him." UNTALIC});
                if (reply2 == 1) part++; // comply
                else if (reply2 == 2) { // threaten
                    dialougeBox("Civilain", GRAY, "CIVILIAN_3b");
                    part = 4;}
            break;}

            case 2:{ // fight the fangwolves
                if (gauntlet(fangwolfPack, "Fangwolf", "pack") == 2 ) part++;
            break;}

            case 3:{ // finish fangwolf quest
                dialougeBox("Civilain", GRAY, "CIVILIAN_4", true);
                questTakeItems(pelt, 3);
            break;}

            case 4:{ // Meet Corvin
                dialougeBox("Corvin Ash?", GRAY, "CORVIN_1", true);
                int reply3 = reply({"Haney sent me, said you could help me avenge my party."});
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_2");
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_3");
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_4", true);
                int reply4 = reply({"You're a real piece of work huh?", "Aren't I your last hope?"});
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_5", true);
                int reply5 = reply({"I'm in.", "I don't need you.", "What's in it for me?"});

                switch (reply5){
                case 1: dialougeBox("Corvin Ash", DEEPRED, "CORVIN_6a"); progress++; break;
                case 2: dialougeBox("Corvin Ash", DEEPRED, "CORVIN_6b"); progress++; break;
                case 3: dialougeBox("Corvin Ash", DEEPRED, "CORVIN_6c"); progress++; break;
                default: break;}

            break;}

            default: break;
            }
        }
    }
}

void quest3_FightBandits() {
    while(progress == 3){
        static int part = 1;
        char option = options();
        if (option == '1'){
            switch (part){
            case 1: { 
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_7", true);
                int reply1 = reply({"Isn't that a bit dishonorable?.", "Don't underestimate me."});
                if(reply1 == 1) dialougeBox("Corvin Ash", DEEPRED, "CORVIN_8a");
                if(reply1 == 2) dialougeBox("Corvin Ash", DEEPRED, "CORVIN_8b");
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_9");
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_10", true);
                cout << endl << "Hint: If a character tells you to fight something, use the fight feature in the main menu..." << endl;
                pressEnter();
                part++;
            break;}

            case 2:{
                if(findItem(flesh) != -1) part++;
                else cout << "Fight monsters until one drops flesh. You need it for the next quest." << endl;
            break;}

            case 3:{
                dialougeBox("Corvin Ash", DEEPRED, "CORVIN_11");
                addItem(longKnife);
                narrationBox(SANDY, "NAR_4");
                part++;
            break;}

            case 4:{
                narrationBox(SANDY, "NAR_5");
                narrationBox(SANDY, "NAR_6");
                dialougeBox("Brutus Blackbane", BLACK, "BLACKBANE_1", true);
                int reply2 = reply({"You'll pay for what you've done Blackbane!"});
                dialougeBox("Brutus Blackbane", BLACK, "BLACKBANE_2");
                dialougeBox("Bandit", BLACK, "BANDIT_1");
                dialougeBox("Corvin Ash", DEEPRED, "BANDIT_12", true);
                narrationBox(DARKBLUE, "NAR_7");
                dialougeBox("Bandit", BLACK, "BANDIT_2");
                bool isRight = false;
                while(!isRight){
                    narrationBox(DARKBLUE, "NAR_8", true);
                    int reply3 = reply({"Inspect the Lock.", "Inspect the bars.", "Inspect the lantern."});
                    if(reply3 == 1) narrationBox(DARKBLUE, "NAR_9a");
                    if(reply3 == 2) narrationBox(DARKBLUE, "NAR_9b");
                    if(reply3 == 3) narrationBox(DARKBLUE, "NAR_9c");
                }
                narrationBox(DARKBLUE, "NAR_10");
                dialougeBox("Bandit", BLACK, "BANDIT_3");
                gauntlet(banditGroup, "Bandit", "Blackbane Bandits");
                dialougeBox("Bandit", BLACK, "BANDIT_4");

            break;}


            default: break;
            }
        }
    }
}

// Helper functions for streamlining the code above --------------------------

bool questTakeItems(Item itemToTake, int amount) {
    int index = findItem(itemToTake);

    // Check if item exists and player has enough
    if (index == -1 || player.inventory.at(index).quantity < amount) {
        cout << "You don't have enough " << itemToTake.getColor() << itemToTake.getName() << NORMAL "." << endl;
        return false;
    }

    // Remove the required amount
    for (int i = 0; i < amount; i++) {
        removeItem(itemToTake);
    }

    return true;
}

