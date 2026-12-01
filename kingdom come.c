#include <stdio.h>
#include <string.h>
#include <ctype.h>

char kingdom_name[31];
int is_Game_Over = 0;
int month = 1, year = 1326, people_amount = 3, food_amount = 12, action = 2, books = 0, fishing_rod = 0, bandages = 0, axe = 0, pickaxe = 0, hoe = 0, wrench = 0, rifle = 0, silencer = 0, machineries = 0, chemical_x = 0, blueprints = 0, cooking_pot = 0, fuels = 0, enriched_uranium = 0, wood = 0, leather = 0, cotton = 0, iron = 0, stone = 0, coal = 0, sulfur = 0, copper = 0, silver = 0, glass = 0, gold = 0, bricks = 0, clay = 0, crude_oil = 0, uranium = 0;
int famine = 0; //ranging from 0-100(enough food for everyone, everyone starving)
int Invalid_Streak = 0;

typedef struct
{
    int people;
    int tools;
}Job;
Job lumber = {1, 0};
Job miner = {1, 0};
Job toolsmith = {0, 1};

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

int main()
{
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

void next_month()
{
    month++;
    printf("A month has passes...\n");
    if(food_amount < people_amount)
    {
        //starvation
        famine_calculation();
    }
    food_amount -= people_amount; // food calculation
    if (food_amount < 0) food_amount =0;

    //active random event possibly.
    show_stat();
    show_command();

}

void famine_calculation()
{
    if (food_amount <= 0) is_Game_Over = 1;
    else if ((float)food_amount < (float)people_amount * 0.1) famine += 100;
    else if ((float)food_amount < (float)people_amount * 0.5) famine += 50;
    else if ((float)food_amount < (float)people_amount * 0.9) famine += 20;

    printf("%d\n", famine);

    // Cap famine at 100
    if (famine > 100) {
        famine = 100;
    }
}

void show_stat()
{
    printf("it's %s 1st %d AD\n", get_Month_Name(month), year);
    printf("Status: None\n");
    printf("Action: %d\n", action);
    printf("Food: %d\n", food_amount);
    printf("People: %d\n", people_amount);
}

void show_command()
{
    printf("Here are list of action you can do:\n");
    printf(" - \"stat\" | check year, status, action, people, and food.\n");
    printf(" - \"help\" | show a list of command you can use\n");
    printf(" - \"next_month\" | skip to next month\n");
    printf(" - \"job_list\" | show a list of job\n");
    printf(" - \"assign_job\" | assign unemployed(if able) to a job (1 action)\n");
}

void show_job_list()
{
    printf("\"Lumber\" : Cut wood and earn you 30 wood a month(per person).\n");
    printf("\"Miner\" : Mine stone and earn you 20 stone a month(per person).\n");
    printf("\"Toolsmith\" : Make tool per action(per person). ex 2 tool smith  x 2 action = 4 tool.\n");
    printf("\"Unemployed\" : This is you.\n");
}

void assign_job()
{
    show_job_list();
    printf("type \"exit\" to cancel this action anytime.\n");

    char inp[31];
    int amount;

    while(1)
    {
        printf("Assigned Job: ");
        scanf("%s", inp);
        str_tolower(inp);
        if(strcmp("exit", inp) == 0)
        {
            printf("returning to main...\n");
            return;
        }
        if(strcmp("lumber", inp) == 0);
        if(strcmp("miner", inp) == 0);
        else
        {
            printf("Invalid Job.\n");
            continue;
        }
        break;
    }
    printf("amount of people: ");
    scanf("%i", amount);
    if(strcmp("Lumber", inp) == 0);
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
    //someone pls made this actually return month

    return "MONTH";
}
