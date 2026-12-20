#include <ostream>
#include <string>
#include <vector>
#pragma once

using namespace std;

enum class Status
{
    Available,
    Injured,
    Suspended,
    Resting
};

enum Position
{
    Goalkeeper,
    Defender,
    Midfielder,
    Forward
};

enum Team
{
    Levski,
    CSKA,
    Ludogorets,
    Lokomotiv,
    Sayana
};

// ---- Helpers for the enums  ----

const vector<Status>& allStatuses();
const vector<Position>& allPositions();
const vector<Team>& allTeams();

bool isValid(Position p);  
bool isValid(Team t);

string statusToToken(Status s);               // "AVAILABLE", "INJURED", ... (files / input)
Status statusFromToken(const string& token);
string statusToText(Status s);              

string positionToString(Position p);          // "Goalkeeper", "Defender", ...
Position positionFromString(const string& s); // also accepts GK / DF / MF / FW

string teamToString(Team t);                  // "Levski", "CSKA", ...
Team teamFromString(const string& s);


// Base class: the common data of any object traded on the market.
class MarketItem {
private:
    int id_;
    double price_;  // Price evaluation in EUR
    Status status_;

public:
    MarketItem();
    MarketItem(int id, double price, Status status = Status::Available);
    virtual ~MarketItem() = default;

    int getId() const;
    double getPrice() const;
    Status getStatus() const;

    void setId(int id);          
    void setPrice(double price); 
    void setStatus(Status status);

    virtual void print(ostream& os) const;

    friend ostream& operator<<(ostream& os, const MarketItem& item);
};