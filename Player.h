#include "MarketItem.h"
#include <string>
#pragma once

using namespace std;

// A football player: a MarketItem with player-specific data.
class Player : public MarketItem {
private:
    std::string name_;
    Position position_;
    int age_;
    Team team_;
    int goals_;
    int assists_;
    int matches_;

public:
    Player();
    Player(const std::string& name, Position position, int age, Team team, double price,
        int goals = 0, int assists = 0, int matches = 0, int id = 0,
        Status status = Status::Available);

    const std::string& getName() const;
    Position getPosition() const;
    int getAge() const;
    Team getTeam() const;
    int getGoals() const;
    int getAssists() const;
    int getMatches() const;

    // Setters validate their input and throw std::invalid_argument.
    void setName(const std::string& n);
    void setPosition(Position p);
    void setAge(int a);
    void setTeam(Team t);
    void setGoals(int g);
    void setAssists(int a);
    void setMatches(int m);

    void print(std::ostream& os) const override;

    // State file record: id|STATUS|price|name|Position|age|Team|goals|assists|matches
    std::string toStateRecord() const;
    static Player fromStateRecord(const std::string& line);

    // Import record: name|Position|age|Team|price[|goals|assists|matches]
    static Player fromImportRecord(const std::string& line);
};


