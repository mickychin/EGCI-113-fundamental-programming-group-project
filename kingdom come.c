#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

char kingdom_name[31];
int is_Game_Over = 0;
int month = 1, year = 1326, people_amount = 3, food_amount = 12, action = 4, total_months = 0, army_personnel = 0, at_war = 0, can_use_doctor = 0, chef_used = 0, mechanic_crafts = 0, factory_crafts = 0;
int books = 0, fishing_rod = 0, bandages = 0, axe = 0, pickaxe = 0, hoe = 0, wrench = 0, rifle = 0, silencer = 0, machineries = 0, chemical_x = 0, blueprints = 0, cooking_pot = 0, fuels = 0, enriched_uranium = 0, wood = 0, leather = 0, cotton = 0, iron = 0, stone = 0, coal = 0, sulfur = 0, copper = 0, silver = 0, glass = 0, gold = 0, bricks = 0, clay = 0, crude_oil = 0, uranium = 0, smithing_table = 1; //materials & items
int famine = 0; //ranging from 0-100(enough food for everyone, everyone starving)
int Invalid_Streak = 0;
float army_str = 0, mood = 10.0;

typedef struct
{
    int people;
    int tools;
}Job;
Job lumber = {1, 0};
Job miner = {1, 0};
Job toolsmith = {0, 1};
Job unemployed = {1,0};
Job student = {0, 0};
Job fisherman = {0, 0};
Job doctor = {0, 0};
Job farmer = {0, 0};
Job builder = {0, 0};
Job soldier = {0, 0};
Job factory_labor = {0, 0};
Job scientist = {0, 0};
Job chef = {0, 0};
Job psychologist = {0, 0};
Job engineer = {0, 0};
Job mechanic = {0, 0};
Job researcher = {0, 0};
Job nuclear_physicist = {0, 0};
Job butcher = {0, 0};
Job secret_agent = {0, 0};
Job tank_commander = {0, 0};
Job pilot = {0, 0};

void pick_Kingdom_name();
void show_stat();
void show_command();
void show_job_list();
void assign_job();
void take_input();
void str_tolower(char *input);
void next_month();
void famine_calculation();
const char* get_Month_Name(int n);
void civil_state();
void war_state();
void resolve_war(const char *enemy_name, float enemy_str, int enemy_personnel, int is_civil_war);
void craft_item();
void use_chef();
void use_doctor();
void show_items();
void population_growth();

int main()
{
    srand(time(NULL));
    pick_Kingdom_name();

    show_stat();
    show_command();

    take_input();
}

void take_input()
{
    char inp[31];
    while(is_Game_Over == 0)
    {
        scanf("%s", inp);
        str_tolower(inp);
        if(strcmp("stat", inp) == 0) show_stat();
        else if(strcmp("help", inp) == 0) show_command();
        else if(strcmp("next_month", inp) == 0) next_month();
        else if(strcmp("job_list", inp) == 0) show_job_list();
        else if(strcmp("assign_job", inp) == 0) assign_job();
        else if(strcmp("craft", inp) == 0) craft_item();
        else if(strcmp("use_chef", inp) == 0) use_chef();
        else if(strcmp("use_doctor", inp) == 0) use_doctor();
        else if(strcmp("item", inp) == 0) show_items();
        else
        {
            printf("Invalid command, try again!\n");
            Invalid_Streak++;
            if(Invalid_Streak > 5)
            {
                printf("Need help? try typing \"help\"\n");
                Invalid_Streak = 0;
            }
            continue;
        }
        Invalid_Streak = 0;
    }
}

void str_tolower(char *input)
{
    for (; *input != '\0'; input++)
    {
        *input = tolower(*input);
    }
}
void population_growth()
{
    char inp[31];
    while(1)
    {
        printf("3 new people want to join your kingdom. Accept them? (yes/no): ");
        scanf("%30s", inp);
        str_tolower(inp);

        if(strcmp("yes", inp) == 0)
        {
            people_amount += 3;
            unemployed.people += 3;
            action += 1;
            printf("You accepted 3 new people! (+3 unemployed, +1 action) (Actions left: %d)\n", action);
            break;
        }
        else if(strcmp("no", inp) == 0)
        {
            printf("Murderer!\n");
            break;
        }
        else
        {
            printf("Please type \"yes\" or \"no\".\n");
        }
    }
}
void next_month()
{
    month++;
    total_months++;
    if(month > 12)
    {
        month = 1;
        year++;
    }
    action = 4;
    chef_used = 0;
    mechanic_crafts = 0;
    factory_crafts = 0;
    printf("A month has passes...\n");
    population_growth();
    //resources
    wood += lumber.people * 30;
    if(miner.people > 0)
    {
        stone += miner.people * 20;
        iron += miner.people * 5;
        coal += miner.people * 5;
        copper += miner.people * 3;
        silver += miner.people * 2;
        gold += miner.people * 1;
        uranium += (rand() % (miner.people + 1));
    }
    food_amount += farmer.people * 5;
    cotton += farmer.people * 4;
    leather += butcher.people * 4;
    clay += builder.people * 5;
    bricks += builder.people * 4;
    glass += builder.people * 3;
    crude_oil += factory_labor.people * 4;
    for(int i = 0; i < fisherman.people; i++)
    {
        food_amount += (rand() % 5) + 3; //3-7 random food
    }

    if(total_months % 2 == 0) //every 2 months engineer will produce sulfur (2 per engineer)
    {
        sulfur += engineer.people * 2;
    }
    //army
    army_str += soldier.people * 0.5;
    army_personnel += soldier.people * 1;

    army_str += tank_commander.people * 3.0;
    army_personnel += tank_commander.people * 1;

    army_str += pilot.people * 2.0;
    army_personnel += pilot.people * 1;

    for(int i = 0; i < secret_agent.people; i++)
    {
        army_str += (rand() % 2) + 2; //2-3 random army str
    }

    if(total_months % 2 == 0)
    {
        army_str += scientist.people * 3.0;
        for(int i = 0; i < researcher.people; i++)
        {
            army_str += (rand() % 4) + 2; //2-5 random army str
        }
    }

    if(total_months % 8 == 0)
    {
        for(int i = 0; i < nuclear_physicist.people; i++)
        {
            army_str += (rand() % 15) + 2; //2-16 random army str
        }
    }
    //food
    food_amount -= people_amount; // food calculation
    if (food_amount < 0) food_amount = 0;

    if(food_amount < people_amount)
    {
        //starvation
        famine_calculation();
    }
    else if(famine > 0)
    {
        famine -= 10; // slowly recover when there is enough food
        if(famine < 0) famine = 0;
    }
    //civil war
    if(is_Game_Over == 0)
    {
        mood -= 1.0;
        mood += psychologist.people * 0.5;
        if(mood < 0)
        {
            civil_state();
        }
    }
    //war
    if(total_months > 6 && at_war == 0 && is_Game_Over == 0)
    {
        if((rand() % 100) < 10)
        {
            war_state();
        }
    }
    if(is_Game_Over == 1)
    {
        printf("GAME OVER!\n");
        return;
    }
    //active random event possibly.
    show_stat();
    show_command();

}

void famine_calculation()
{
    if (food_amount <= 0) famine += 100;
    else if ((float)food_amount < (float)people_amount * 0.1) famine += 100;
    else if ((float)food_amount < (float)people_amount * 0.5) famine += 50;
    else if ((float)food_amount < (float)people_amount * 0.9) famine += 20;
    // Cap famine at 100
    if (famine >= 100)
    {
        famine = 100;
        is_Game_Over = 1;
    }
    printf("Famine: %d%%\n", famine);
}

void show_stat()
{
    printf("it's %s 1st %d AD\n", get_Month_Name(month), year);
    printf("Status: None\n");
    printf("Mood: %.1f\n", mood);
    printf("Action: %d\n", action);
    printf("Food: %d\n", food_amount);
    printf("People: %d\n", people_amount);
    int counts[] = {
        unemployed.people, toolsmith.people, student.people, fisherman.people,
        doctor.people, lumber.people, miner.people, farmer.people,
        builder.people, soldier.people, factory_labor.people, scientist.people,
        chef.people, psychologist.people, engineer.people, mechanic.people,
        researcher.people, nuclear_physicist.people, butcher.people,
        secret_agent.people, tank_commander.people, pilot.people
    };
    const char *names[] = {
        "unemployed", "toolsmith", "student", "fisherman",
        "doctor", "lumber", "miner", "farmer",
        "builder", "soldier", "factory labor", "scientist",
        "chef", "psychologist", "engineer", "mechanic",
        "researcher", "nuclear physicist", "butcher",
        "secret agent", "tank commander", "pilot"
    };

    int first = 1;
    for(int i = 0; i < 22; i++)
    {
        if(counts[i] > 0)
        {
            if(!first) printf(", ");
            printf("%d %s", counts[i], names[i]);
            first = 0;
        }
    }
    printf(")\n");
    printf("Army Strength: %.1f | Army Personnel: %d\n", army_str, army_personnel);
}

void show_command()
{
    printf("Here are list of action you can do:\n");
    printf(" - \"stat\" | check year, status, action, people, and food.\n");
    printf(" - \"help\" | show a list of command you can use\n");
    printf(" - \"next_month\" | skip to next month\n");
    printf(" - \"job_list\" | show a list of job\n");
    printf(" - \"assign_job\" | assign unemployed(if able) to a job (1 action)\n");
    printf(" - \"craft\" | craft tools, machineries, or chemicals\n");
    printf(" - \"use_chef\" | use chef to multiply current food by 1.5 (1 action, once/month)\n");
    printf(" - \"use_doctor\" | recover army strength and personnel after a war\n");
    printf(" - \"item\" | show a list of all your materials and crafted items\n");
}
void show_items()
{
    printf("\n--- MATERIALS ---\n");
    printf("Wood: %d | Stone: %d | Iron: %d | Coal: %d | Copper: %d\n", wood, stone, iron, coal, copper);
    printf("Silver: %d | Gold: %d | Sulfur: %d | Uranium: %d | Crude Oil: %d\n", silver, gold, sulfur, uranium, crude_oil);
    printf("Clay: %d | Bricks: %d | Glass: %d | Cotton: %d | Leather: %d\n", clay, bricks, glass, cotton, leather);

    printf("\n--- CRAFTED ITEMS & TOOLS ---\n");
    printf("Smithing Table: %d | Books: %d | Fishing Rod: %d | Bandages: %d\n", toolsmith.tools, books, fishing_rod, bandages);
    printf("Axe: %d | Pickaxe: %d | Hoe: %d | Wrench: %d\n", axe, pickaxe, hoe, wrench);
    printf("Rifle: %d | Silencer: %d | Cooking Pot: %d | Blueprints: %d\n", rifle, silencer, cooking_pot, blueprints);
    printf("Machineries: %d | Fuels: %d | Chemical X: %d | Enriched Uranium: %d\n", machineries, fuels, chemical_x, enriched_uranium);
}
void show_job_list()
{
    printf("\"Toolsmith\" : Make tool per action(per person). ex 2 tool smith  x 2 action = 4 tool. (%d)\n", toolsmith.people);
    printf("\"Student\" : Studies to advance into specialized roles. (%d)\n", student.people);
    printf("\"Fisherman\" : Catches fish to supply food every month. (%d)\n", fisherman.people);
    printf("\"Doctor\" : Recovers army strength and personnel after a war. (%d)\n", doctor.people);
    printf("\"Lumber\" : Cuts wood every month. (%d)\n", lumber.people);
    printf("\"Miner\" : Mines stone and ores every month. (%d)\n", miner.people);
    printf("\"Farmer\" : Grows food and cotton every month. (%d)\n", farmer.people);
    printf("\"Builder\" : Produces clay, bricks, and glass every month. (%d)\n", builder.people);
    printf("\"Soldier\" : Increases army strength and personnel. (%d)\n", soldier.people);
    printf("\"Factory Labor\" : Produces crude oil and crafts advanced chemicals. (%d)\n", factory_labor.people);
    printf("\"Scientist\" : Increases army strength every 2 months. (%d)\n", scientist.people);
    printf("\"Chef\" : Multiplies current food by 1.5 using 1 action. (%d)\n", chef.people);
    printf("\"Psychologist\" : Increases overall mood every month. (%d)\n", psychologist.people);
    printf("\"Engineer\" : Generates sulfur every 2 months. (%d)\n", engineer.people);
    printf("\"Mechanic\" : Crafts machineries up to 2 times a month. (%d)\n", mechanic.people);
    printf("\"Researcher\" : Increases army strength every 2 months. (%d)\n", researcher.people);
    printf("\"Nuclear Physicist\" : Massively increases army strength every 8 months. (%d)\n", nuclear_physicist.people);
    printf("\"Butcher\" : Produces leather every month. (%d)\n", butcher.people);
    printf("\"Secret Agent\" : Increases army strength every month. (%d)\n", secret_agent.people);
    printf("\"Tank Commander\" : Heavily increases army strength and personnel. (%d)\n", tank_commander.people);
    printf("\"Pilot\" : Increases army strength and personnel from the skies. (%d)\n", pilot.people);
    printf("\"Unemployed\" : This is you. (%d)\n", unemployed.people);
}

void assign_job()
{
    if(action <= 0)
    {
        printf("Not enough action!\n");
        return;
    }

    show_job_list();
    printf("type \"exit\" to cancel this action anytime.\n");

    char inp[31];
    int amount;
    int *from_people = NULL;
    int *to_people = NULL;
    int *req_item = NULL;

    while(1)
    {
        printf("Assigned Job: ");
        scanf(" %30[^\n]", inp);
        str_tolower(inp);
        if(strcmp("exit", inp) == 0)
        {
            return;
        }
        else if(strcmp("toolsmith", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &toolsmith.people;
            req_item = &toolsmith.tools;
        }
        else if(strcmp("student", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &student.people;
            req_item = &books;
        }
        else if(strcmp("fisherman", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &fisherman.people;
            req_item = &fishing_rod;
        }
        else if(strcmp("doctor", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &doctor.people;
            req_item = &bandages;
        }
        else if(strcmp("lumber", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &lumber.people;
            req_item = &axe;
        }
        else if(strcmp("miner", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &miner.people;
            req_item = &pickaxe;
        }
        else if(strcmp("farmer", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &farmer.people;
            req_item = &hoe;
        }
        else if(strcmp("builder", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &builder.people;
            req_item = &wrench;
        }
        else if(strcmp("soldier", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &soldier.people;
            req_item = &rifle;
        }
        else if(strcmp("factory labor", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &factory_labor.people;
            req_item = &machineries;
        }
        else if(strcmp("scientist", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &scientist.people;
            req_item = &blueprints;
        }
        else if(strcmp("chef", inp) == 0)
        {
            from_people = &unemployed.people;
            to_people = &chef.people;
            req_item = &cooking_pot;
        }
        else if(strcmp("psychologist", inp) == 0)
        {
            from_people = &student.people;
            to_people = &psychologist.people;
            req_item = &books;
        }
        else if(strcmp("engineer", inp) == 0)
        {
            from_people = &builder.people;
            to_people = &engineer.people;
            req_item = &blueprints;
        }
        else if(strcmp("mechanic", inp) == 0)
        {
            from_people = &builder.people;
            to_people = &mechanic.people;
            req_item = &wrench;
        }
        else if(strcmp("researcher", inp) == 0)
        {
            from_people = &scientist.people;
            to_people = &researcher.people;
            req_item = &chemical_x;
        }
        else if(strcmp("nuclear physicist", inp) == 0)
        {
            from_people = &scientist.people;
            to_people = &nuclear_physicist.people;
            req_item = &enriched_uranium;
        }
        else if(strcmp("butcher", inp) == 0)
        {
            from_people = &farmer.people;
            to_people = &butcher.people;
            req_item = &axe;
        }
        else if(strcmp("secret agent", inp) == 0)
        {
            from_people = &soldier.people;
            to_people = &secret_agent.people;
            req_item = &silencer;
        }
        else if(strcmp("tank commander", inp) == 0)
        {
            from_people = &soldier.people;
            to_people = &tank_commander.people;
            req_item = &machineries;
        }
        else if(strcmp("pilot", inp) == 0)
        {
            from_people = &soldier.people;
            to_people = &pilot.people;
            req_item = &fuels;
        }
        else
        {
            printf("Invalid Job.\n");
            continue;
        }
        break;
    }

    printf("amount of people: ");
    scanf("%i", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount.\n");
        return;
    }
    if(*from_people < amount)
    {
        printf("Not enough people in the required previous job! (Have: %d)\n", *from_people);
        return;
    }
    if(*req_item < amount)
    {
        printf("Not enough required materials/tools! (Have: %d)\n", *req_item);
        return;
    }

    *from_people -= amount;
    *req_item -= amount;
    *to_people += amount;
    action--;
    printf("Assigned %d people to %s! (Actions left: %d)\n", amount, inp, action);
}
void resolve_war(const char *enemy_name, float enemy_str, int enemy_personnel, int is_civil_war)
{
    //(army str1 + army personnel1) - (army str2 + army personnel2)
    float outcome = (army_str + army_personnel) - (enemy_str + enemy_personnel);

    printf("\n=== WAR REPORT vs %s ===\n", enemy_name);
    printf("Your Army -> Strength: %.1f | Personnel: %d\n", army_str, army_personnel);
    printf("%s Army -> Strength: %.1f | Personnel: %d\n", enemy_name, enemy_str, enemy_personnel);

    if(outcome > 0)
    {
        printf("%s got conquered!\n", enemy_name);
        //for remaining army
        army_str=army_str-enemy_str;
        army_personnel=army_personnel-enemy_personnel;
        // Transfer people that isn't in the army
        int *capturable_jobs[] = {
            &unemployed.people, &toolsmith.people, &student.people, &fisherman.people,
            &doctor.people, &lumber.people, &miner.people, &farmer.people,
            &builder.people, &factory_labor.people, &scientist.people, &chef.people,
            &psychologist.people, &engineer.people, &mechanic.people, &researcher.people,
            &nuclear_physicist.people, &butcher.people, &secret_agent.people
        };
        const char *capturable_names[] = {
            "Unemployed", "Toolsmith", "Student", "Fisherman",
            "Doctor", "Lumber", "Miner", "Farmer",
            "Builder", "Factory Labor", "Scientist", "Chef",
            "Psychologist", "Engineer", "Mechanic", "Researcher",
            "Nuclear Physicist", "Butcher", "Secret Agent"
        };

        int gained_total = 0;
        for(int i = 0; i < 19; i++)
        {
            int captured = rand() % 3; //0 - 2 citizens per 
            if(captured > 0)
            {
                *capturable_jobs[i] += captured;
                people_amount += captured;
                gained_total += captured;
                printf(" + Captured %d %s\n", captured, capturable_names[i]);
            }
        }
        printf("Total citizens gained: %d\n", gained_total);
        can_use_doctor = 1;
    }
    else
    {
        printf("%s is no more.\n", kingdom_name);
        army_str = 0;
        army_personnel = 0;
        is_Game_Over = 1;
    }

    at_war = 0;
    if(is_civil_war) mood = 5.0; //Reset mood
}
void civil_state()
{
    if(at_war == 1) return;
    at_war = 1;
    printf("\n!!! CIVIL WAR HAS BROKEN OUT (Mood dropped below 0) !!!\n");
    int traitors_needed = people_amount / 4; //1/4 citizen became a rebel
    if(traitors_needed < 1 && people_amount > 1) traitors_needed = 1;
    int *all_jobs[] = {
        &unemployed.people, &toolsmith.people, &student.people, &fisherman.people,
        &doctor.people, &lumber.people, &miner.people, &farmer.people,
        &builder.people, &soldier.people, &factory_labor.people, &scientist.people,
        &chef.people, &psychologist.people, &engineer.people, &mechanic.people,
        &researcher.people, &nuclear_physicist.people, &butcher.people,
        &secret_agent.people, &tank_commander.people, &pilot.people
    };
    const char *job_names[] = {
        "Unemployed", "Toolsmith", "Student", "Fisherman",
        "Doctor", "Lumber", "Miner", "Farmer",
        "Builder", "Soldier", "Factory Labor", "Scientist",
        "Chef", "Psychologist", "Engineer", "Mechanic",
        "Researcher", "Nuclear Physicist", "Butcher",
        "Secret Agent", "Tank Commander", "Pilot"
    };
    float rebel_str = 0;
    int rebel_personnel = 0;
    int switched = 0;
    int safety = 0;
    while(switched < traitors_needed && safety < 500)
    {
        safety++;
        int idx = rand() % 22;
        if(*all_jobs[idx] > 0)
        {
            (*all_jobs[idx])--;
            people_amount--;
            switched++;
            printf(" - 1 %s switched sides to the Confederacy!\n", job_names[idx]);

            if(idx == 9) { rebel_str += 0.5; rebel_personnel += 1; army_str -= 0.5; army_personnel -= 1; }
            else if(idx == 20) { rebel_str += 3.0; rebel_personnel += 1; army_str -= 3.0; army_personnel -= 1; }
            else if(idx == 21) { rebel_str += 2.0; rebel_personnel += 1; army_str -= 2.0; army_personnel -= 1; }
            else { rebel_str += 1.0; }
        }
    }

    if(army_str < 0) army_str = 0;
    if(army_personnel < 0) army_personnel = 0;

    resolve_war("Confederacy", rebel_str, rebel_personnel, 1);
}
void war_state()
{
    if(at_war == 1) return;
    at_war = 1;
    const char *countries[] = {"Gergynia", "Polygon", "Muttian", "Espia", "Dersian", "Sover Onion"};
    const char *enemy_name = countries[rand() % 6];//random between 6 countries
    //control the enemy army to be in player's range
    int min_str = (int)army_str - 20;
    int max_str = (int)army_str + 7;
    float enemy_str = (float)(min_str + (rand() % (max_str - min_str + 1)));
    if(enemy_str < 0) enemy_str = 0;
    int min_pers = army_personnel - 10;
    int max_pers = army_personnel + 5;
    int enemy_personnel = min_pers + (rand() % (max_pers - min_pers + 1));
    if(enemy_personnel < 0) enemy_personnel = 0;
    printf("\n!!! %s HAS DECLARED WAR ON %s !!!\n", enemy_name, kingdom_name);
    resolve_war(enemy_name, enemy_str, enemy_personnel, 0);
}
void use_chef()
{
    if(chef.people <= 0)
    {
        printf("You don't have any chefs!\n");
        return;
    }
    if(chef_used == 1)
    {
        printf("Chef has already been used this month!\n");
        return;
    }
    if(action <= 0)
    {
        printf("Not enough action!\n");
        return;
    }
    food_amount = (int)(food_amount * 1.5);
    action--;
    chef_used = 1;
    printf("Chef have cooked your food. Current food is now %d. (Actions left: %d)\n", food_amount, action);
}
void use_doctor()
{
    if(doctor.people <= 0)
    {
        printf("You don't have any doctors!\n");
        return;
    }
    if(can_use_doctor == 0)
    {
        printf("Doctors can only be used once right after a war or civil war!\n");
        return;
    }
    army_str += doctor.people * 3.0;
    army_personnel += doctor.people * 2;
    can_use_doctor = 0;
    printf("The dead is risen due to doctor's dark magic! Army Strength: %.1f | Army Personnel: %d (Actions left: %d)\n", army_str, army_personnel, action);
}
void craft_item()
{
    if(action <= 0)
    {
        printf("Not enough action!\n");
        return;
    }
    char inp[31];
    int amount;
    printf("\n--- CRAFTING MENU ---\n");
    printf("[Toolsmith] books (wood, leather, cotton) | fishing rod (wood, cotton, iron) | bandages (cotton, wood) | axe (iron, wood) | pickaxe (iron, wood, stone) | hoe (iron, wood) | wrench (iron, coal) | rifle (iron, wood, sulfur) | silencer (iron, copper, cotton) | blueprints (gold, cotton, coal) | cooking pot (bricks, clay, copper) | fuels (crude oil, coal) | smithing table (wood, iron)\n");
    printf("[Mechanic - %d/2 left] machineries (iron, copper, coal)\n", 2 - mechanic_crafts);
    printf("[Factory Labor - %d/2 left] chemical x (silver, glass, sulfur) | enriched uranium (uranium, gold, glass)\n", 2 - factory_crafts);
    printf("Item to craft (or \"exit\"): ");

    scanf(" %30[^\n]", inp);
    str_tolower(inp);

    if(strcmp("exit", inp) == 0) return;

    printf("Amount to craft: ");
    scanf("%i", &amount);

    if(amount <= 0)
    {
        printf("Invalid amount.\n");
        return;
    }
    //mechanic recipes
    if(strcmp("machineries", inp) == 0)
    {
        if(mechanic.people <= 0) { printf("Requires a Mechanic!\n"); return; }
        if(mechanic_crafts + amount > 2) { printf("Mechanic can only craft %d more time(s) this month!\n", 2 - mechanic_crafts); return; }
        if(iron < amount || copper < amount || coal < amount) { printf("Not enough materials (need %d iron, %d copper, %d coal)!\n", amount, amount, amount); return; }
        iron -= amount; copper -= amount; coal -= amount;
        machineries += amount;
        mechanic_crafts += amount;
        action--;
        printf("Crafted %d Machineries! (Actions left: %d)\n", amount, action);
        return;
    }
    //factory Labor recipes
    if(strcmp("chemical x", inp) == 0)
    {
        if(factory_labor.people <= 0) { printf("Requires Factory Labor!\n"); return; }
        if(factory_crafts + amount > 2) { printf("Factory Labor can only craft %d more time(s) this month!\n", 2 - factory_crafts); return; }
        if(silver < amount || glass < amount || sulfur < amount) { printf("Not enough materials (need %d silver, %d glass, %d sulfur)!\n", amount, amount, amount); return; }
        silver -= amount; glass -= amount; sulfur -= amount;
        chemical_x += amount;
        factory_crafts += amount;
        action--;
        printf("Crafted %d Chemical X! (Actions left: %d)\n", amount, action);
        return;
    }
    if(strcmp("enriched uranium", inp) == 0)
    {
        if(factory_labor.people <= 0) { printf("Requires Factory Labor!\n"); return; }
        if(factory_crafts + amount > 2) { printf("Factory Labor can only craft %d more time(s) this month!\n", 2 - factory_crafts); return; }
        if(uranium < amount || gold < amount || glass < amount) { printf("Not enough materials (need %d uranium, %d gold, %d glass)!\n", amount, amount, amount); return; }
        uranium -= amount; gold -= amount; glass -= amount;
        enriched_uranium += amount;
        factory_crafts += amount;
        action--;
        printf("Crafted %d Enriched Uranium! (Actions left: %d)\n", amount, action);
        return;
    }
    //toolsmith recipes
    if(toolsmith.people <= 0)
    {
        printf("Requires at least 1 Toolsmith!\n");
        return;
    }
    if(strcmp("books", inp) == 0 && wood >= amount && leather >= amount && cotton >= amount)
    {
        wood -= amount; leather -= amount; cotton -= amount; books += amount; action--;
        printf("Crafted %d Books! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("fishing rod", inp) == 0 && wood >= amount && cotton >= amount && iron >= amount)
    {
        wood -= amount; cotton -= amount; iron -= amount; fishing_rod += amount; action--;
        printf("Crafted %d Fishing Rod! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("bandages", inp) == 0 && cotton >= amount && wood >= amount)
    {
        cotton -= amount; wood -= amount; bandages += amount; action--;
        printf("Crafted %d Bandages! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("axe", inp) == 0 && iron >= amount && wood >= amount)
    {
        iron -= amount; wood -= amount; axe += amount; action--;
        printf("Crafted %d Axe! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("pickaxe", inp) == 0 && iron >= amount && wood >= amount && stone >= amount)
    {
        iron -= amount; wood -= amount; stone -= amount; pickaxe += amount; action--;
        printf("Crafted %d Pickaxe! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("hoe", inp) == 0 && iron >= amount && wood >= amount)
    {
        iron -= amount; wood -= amount; hoe += amount; action--;
        printf("Crafted %d Hoe! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("wrench", inp) == 0 && iron >= amount && coal >= amount)
    {
        iron -= amount; coal -= amount; wrench += amount; action--;
        printf("Crafted %d Wrench! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("rifle", inp) == 0 && iron >= amount && wood >= amount && sulfur >= amount)
    {
        iron -= amount; wood -= amount; sulfur -= amount; rifle += amount; action--;
        printf("Crafted %d Rifle! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("silencer", inp) == 0 && iron >= amount && copper >= amount && cotton >= amount)
    {
        iron -= amount; copper -= amount; cotton -= amount; silencer += amount; action--;
        printf("Crafted %d Silencer! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("blueprints", inp) == 0 && gold >= amount && cotton >= amount && coal >= amount)
    {
        gold -= amount; cotton -= amount; coal -= amount; blueprints += amount; action--;
        printf("Crafted %d Blueprints! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("cooking pot", inp) == 0 && bricks >= amount && clay >= amount && copper >= amount)
    {
        bricks -= amount; clay -= amount; copper -= amount; cooking_pot += amount; action--;
        printf("Crafted %d Cooking Pot! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("fuels", inp) == 0 && crude_oil >= amount && coal >= amount)
    {
        crude_oil -= amount; coal -= amount; fuels += amount; action--;
        printf("Crafted %d Fuels! (Actions left: %d)\n", amount, action);
    }
    else if(strcmp("smithing table", inp) == 0 && wood >= amount && iron >= amount)
    {
        wood -= amount; iron -= amount; toolsmith.tools += amount; action--;
        printf("Crafted %d Smithing Table! (Actions left: %d)\n", amount, action);
    }
    else
    {
        printf("Invalid item name or not enough materials!\n");
    }
}
void pick_Kingdom_name()
{
    char inp[31];
    printf("Welcome to Kingdom come ahh game.\n");
    do
    {
        printf("Your kingdom must have a name(Max 30 character): ");
        scanf("%s", inp);
        strcpy(kingdom_name, inp);
        printf("Your kingdom will be named %s (yes/no)\n", kingdom_name);
        scanf("%s", inp);
        str_tolower(inp);
    } while(strcmp(inp, "yes"));
}

const char* get_Month_Name(int n)
{
    const char* months[] = {
        "January", "February", "March", "April",
        "May", "June", "July", "August",
        "September", "October", "November", "December"
    };
    if(n >= 1 && n <= 12)
    {
        return months[n - 1];
    }
    return "MONTH";
}
