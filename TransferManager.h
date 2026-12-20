#pragma once
#include <algorithm>
#include <iterator>
#include <ostream>
#include <string>
#include <vector>

#include "Player.h"

using namespace std;

enum class SortKey { Id, Name, Price, Age, Goals, Team };

struct ImportResult {
    int added = 0;
    int skipped = 0;
    vector<string> errors;
};

// Manages the list of players: add/remove, search, sort and file handling.
class TransferManager {
private:
    vector<Player> players_;
    int nextId_;

    bool isDuplicate(const Player& p) const;

    template <typename Pred>
    vector<Player> filter(Pred pred) const {
        vector<Player> out;
        copy_if(players_.begin(), players_.end(), back_inserter(out), pred);
        return out;
    }

public:
    TransferManager();
    explicit TransferManager(const vector<Player>& initial);

    const vector<Player>& getPlayers() const;
    int getNextId() const;
    size_t size() const;
    double getTotalValue() const;

    int addPlayer(Player p);      
    void removePlayer(int id);    
    Player* findById(int id);
    const Player* findById(int id) const;

    vector<Player> searchByName(const string& part) const;
    vector<Player> searchByTeam(Team team) const;
    vector<Player> searchByPosition(Position pos) const;
    vector<Player> searchByPriceRange(double lo, double hi) const;
    vector<Player> searchByAgeRange(int lo, int hi) const;

    void sortBy(SortKey key, bool ascending = true);

    ImportResult importFromFile(const string& path);
    void saveToFile(const string& path) const;
    void loadFromFile(const string& path);

    friend ostream& operator<<(ostream& os, const TransferManager& m);
};

