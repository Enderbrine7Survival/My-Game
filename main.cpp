#include <iostream>
#include <random>
#include <vector>
#include <chrono>
#include <string>

using namespace std;

//1-999 atk, 1000-x def

struct gearDef{
    int id;
    int defense;
    char type;
    string name;
    int cost;
};

struct gearAtk{
    int id;
    int damage;
    int criticalChance;
    char type;
    string name;
    int cost;
};

class Enemy{
    private:
        int health;
        int atk;
        int def;
    public:
        vector<pair<const char,int>>gear{
            {'h',0},
            {'c',0},
            {'l',0},
            {'b',0},
            {'w',0}
        };
};

class Player{
    private:
        int health;
        int atk;
        int def;
    public:
        int points;
        Player(){
            points=10;
        }
        void pointDeduct(int pointCost){
            points-=pointCost;
        }
        vector<pair<const char,int>>gear{
            {'h',0},
            {'c',0},
            {'l',0},
            {'b',0},
            {'w',0}
        };
};

void gearList(const vector<gearDef>&defensiveGear,const vector<gearAtk>&offensiveGear){
    for(int i=0;i<defensiveGear.size();i++){
        cout<<"ID "<<defensiveGear[i].id<<' '<<defensiveGear[i].name<<' '<<defensiveGear[i].defense<<"def"<<" Cost: "<<defensiveGear[i].cost<<endl;
        if(defensiveGear[i].type=='b') cout<<endl;
    }
    for(auto &i:offensiveGear) cout<<"ID "<<i.id<<' '<<i.name<<' '<<i.damage<<"atk"<<' '<<i.criticalChance<<"%crit"<<" Cost: "<<i.cost<<endl;
}
template <typename T>
pair<int,bool>eqSearch(const vector<T>&gearVec,const string &select){
    pair<int,bool>data={0,0};
    try{
        for(const auto &i:gearVec){
            if(i.name==select || i.id==stoi(select)){
                data.first=i.id;
                data.second=true;
                break;
            }
        }
    }
    catch(const std::exception&){
        for(const auto &i:gearVec){
            if(i.name==select){
                data.first=i.id;
                data.second=true;
                break;
            }
        }
    }
    return data;
}

template<typename T>
void searchCondition(const vector<T>&gearVec,Player &mainPlayer,vector<char>&typ,int &i){
    string select;

    pair<int,bool>searchResult;

    int gearDetermine;
    if(i<4){
        gearDetermine=1000;
    }
    else{
        gearDetermine=1;
    }

    while(searchResult.second==0){
        cin>>select;
        if(select=="/") return;
        searchResult=eqSearch(gearVec,select);
        if(searchResult.second==0) cout<<"Invalid Gear\n";
    }

    if(gearVec[searchResult.first-gearDetermine].type==typ[i]){
        if(mainPlayer.points>=gearVec[searchResult.first-gearDetermine].cost){
            mainPlayer.pointDeduct(gearVec[searchResult.first-gearDetermine].cost);
            mainPlayer.gear[i].second=searchResult.first;
            cout<<"Points left : "<<mainPlayer.points<<endl;
        }
        else{
            cout<<"Not enough points!\n"<<endl;
            searchCondition(gearVec,mainPlayer,typ,i);
        }
    }
    else{
        cout<<"Invalid Gear!\n";
        searchCondition(gearVec,mainPlayer,typ,i);
    }
}

void gearSelection(Player &mainPlayer,const vector<gearDef>&defensiveGear,const vector<gearAtk>&offensiveGear){
    gearList(defensiveGear,offensiveGear);

    string select;

    pair<int,bool>searchResult = {0,0};

    vector<char>typ = {'h','c','l','b','w'};

    cout<<endl<<mainPlayer.points<<" points to spend";

    cout<<endl<<"Select gear for yourself by name or id(type '/' for no selection)"<<endl;

    vector<string>eq = {"Helmet : ","Chestplate : ","Leggings : ","Boots : ","Weapon : "};

    for(int i=0;i<typ.size();i++){
        cout<<eq[i];
        if(i<4) searchCondition(defensiveGear,mainPlayer,typ,i);
        else searchCondition(offensiveGear,mainPlayer,typ,i);
    }
}

int main()
{
    const vector<gearDef>defensiveGear = {
        {1000,5,'h',"Wooden_Helmet",2},{1001,15,'c',"Wooden_Chestplate",5},{1002,10,'l',"Wooden_Leggings",5},{1003,5,'b',"Wooden_Boots",2},
        {1004,10,'h',"Chain_Helmet",5},{1005,20,'c',"Chain_Chestplate",10},{1006,15,'l',"Chain_Leggings",8},{1007,10,'b',"Chain_Boots",5},
        {1008,20,'h',"Iron_Helmet",10},{1009,30,'c',"Iron_Chestplate",20},{1010,25,'l',"Iron_Leggings",15},{1011,15,'b',"Iron_Boots",10}
    };
    const vector<gearAtk>offensiveGear = {
        {1,10,5,'w',"Wooden_Sword",5},{2,15,5,'w',"Stone_Sword",10}
    };

    Player mainPlayer;
    Enemy enemySample;

    gearSelection(mainPlayer,defensiveGear,offensiveGear);

    auto now = chrono::system_clock::now().time_since_epoch();

    auto seconds = chrono::duration_cast<chrono::seconds>(now).count();

    minstd_rand rng(seconds);

    uniform_int_distribution<int> dist(0,100);

    for(auto &i:mainPlayer.gear) cout<<i.second<<endl;

    cout<<"Points : "<<mainPlayer.points;

    return 0;
}

/*

Gear info separated into 2 structs.
Name search system uses a help vector in order to find id through comparing names with the gear vectors.

History :
Started 22.11.2026
Items & variables 23.11.2026
Equipment (defense) system 24.11.2026
Price system for gear 26.11.2026
Equipment (offense) system 27.11.2026. planned re work of search logic for 28.11.2026
Search logic and equipment logic re work, 28.11.2026
Search logic and equipment re work, 29.11.2026, dropped ~30 lines of code and multiple variable / vector initializations.

*/
