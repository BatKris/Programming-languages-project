#include "TransferManager.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <system_error>

#include "Util.h"

TransferManager::TransferManager() : nextId_(1) {}

TransferManager::TransferManager(const vector<Player>& initial) : nextId_(1) {
    for (const auto& p : initial) addPlayer(p);
}

const vector<Player>& TransferManager::getPlayers() const { return players_; }
int TransferManager::getNextId() const { return nextId_; }
size_t TransferManager::size() const { return players_.size(); }

double TransferManager::getTotalValue() const {
    double s = 0;
    for (const auto& p : players_) s += p.getPrice();
    return s;
}

bool TransferManager::isDuplicate(const Player& p) const {
    return any_of(players_.begin(), players_.end(), [&](const Player& q) {
        return util::toLower(q.getName()) == util::toLower(p.getName()) &&
            q.getTeam() == p.getTeam();
        });
}

int TransferManager::addPlayer(Player p) {
    if (isDuplicate(p))
        throw invalid_argument("Player with this name and team already exists.");
    p.setId(nextId_++);
    players_.push_back(move(p));
    return players_.back().getId();
}

void TransferManager::removePlayer(int id) {
    auto it = find_if(players_.begin(), players_.end(),
        [id](const Player& p) { return p.getId() == id; });
    if (it == players_.end())
        throw invalid_argument("Player with ID " + to_string(id) + " does not exist.");
    players_.erase(it);
}

Player* TransferManager::findById(int id) {
    for (auto& p : players_) if (p.getId() == id) return &p;
    return nullptr;
}

const Player* TransferManager::findById(int id) const {
    for (const auto& p : players_) if (p.getId() == id) return &p;
    return nullptr;
}

vector<Player> TransferManager::searchByName(const string& part) const {
    const string q = util::toLower(util::trim(part));
    return filter([&](const Player& p) { return util::toLower(p.getName()).find(q) != string::npos; });
}

vector<Player> TransferManager::searchByTeam(Team team) const {
    return filter([&](const Player& p) { return p.getTeam() == team; });
}

vector<Player> TransferManager::searchByPosition(Position pos) const {
    return filter([&](const Player& p) { return p.getPosition() == pos; });
}

vector<Player> TransferManager::searchByPriceRange(double lo, double hi) const {
    if (lo > hi) throw invalid_argument("Minimum price is greater than maximum price.");
    return filter([&](const Player& p) { return p.getPrice() >= lo && p.getPrice() <= hi; });
}

vector<Player> TransferManager::searchByAgeRange(int lo, int hi) const {
    if (lo > hi) throw invalid_argument("Minimum age is greater than maximum age.");
    return filter([&](const Player& p) { return p.getAge() >= lo && p.getAge() <= hi; });
}

void TransferManager::sortBy(SortKey key, bool ascending) {
    auto cmp = [key](const Player& a, const Player& b) {
        switch (key) {
        case SortKey::Id: return a.getId() < b.getId();
        case SortKey::Name: return util::toLower(a.getName()) < util::toLower(b.getName());
        case SortKey::Team: return teamToString(a.getTeam()) < teamToString(b.getTeam());
        case SortKey::Price: return a.getPrice() < b.getPrice();
        case SortKey::Age: return a.getAge() < b.getAge();
        case SortKey::Goals: return a.getGoals() < b.getGoals();
        }
        return false;
        };
    stable_sort(players_.begin(), players_.end(), [&](const Player& a, const Player& b) {
        return ascending ? cmp(a, b) : cmp(b, a);
        });
}

// Import: one player per line; blank lines and '#' comments are ignored;
// invalid lines are skipped and reported in the result.
ImportResult TransferManager::importFromFile(const string& path) {
    ifstream in(path);
    if (!in)
        throw runtime_error("File '" + path + "' cannot be opened (missing or no access).");
    ImportResult res;
    string line;
    int lineNo = 0;
    while (getline(in, line)) {
        ++lineNo;
        line = util::trim(line);
        if (line.empty() || line[0] == '#') continue;
        try {
            addPlayer(Player::fromImportRecord(line));
            ++res.added;
        }
        catch (const exception& e) {
            ++res.skipped;
            res.errors.push_back("Line " + to_string(lineNo) + ": " + e.what());
        }
    }
    return res;
}

// Writes through a temporary file so an existing file is never left half-written.
void TransferManager::saveToFile(const string& path) const {
    const string tmp = path + ".tmp";
    {
        ofstream out(tmp);
        if (!out) throw runtime_error("File '" + tmp + "' cannot be created.");
        out << "#TMM_STATE_V2\n";
        out << "NEXT_ID=" << nextId_ << "\n";
        out << "COUNT=" << players_.size() << "\n";
        for (const auto& p : players_) out << p.toStateRecord() << "\n";
        out.flush();
        if (!out) throw runtime_error("Error writing to file '" + tmp + "'.");
    }
    error_code ec;
    filesystem::rename(tmp, path, ec);
    if (ec) {
        filesystem::remove(path, ec);
        filesystem::rename(tmp, path, ec);
        if (ec) throw runtime_error("Error saving to file '" + path + "': " + ec.message());
    }
}

// All-or-nothing: on any error the current state stays untouched.
void TransferManager::loadFromFile(const string& path) {
    ifstream in(path);
    if (!in)
        throw runtime_error("File '" + path + "' cannot be opened (missing or no access).");
    string line;
    if (!getline(in, line) || util::trim(line) != "#TMM_STATE_V2")
        throw runtime_error("Invalid file format (missing #TMM_STATE_V2 header).");

    int next = 0;
    long long count = -1;
    vector<Player> loaded;
    int lineNo = 1;
    while (getline(in, line)) {
        ++lineNo;
        line = util::trim(line);
        if (line.empty()) continue;
        try {
            if (line.rfind("NEXT_ID=", 0) == 0) { next = util::parseInt(line.substr(8), "NEXT_ID"); continue; }
            if (line.rfind("COUNT=", 0) == 0) { count = util::parseInt(line.substr(6), "COUNT"); continue; }
            Player p = Player::fromStateRecord(line);
            if (p.getId() <= 0) throw invalid_argument("ID must be a positive integer.");
            for (const auto& q : loaded)
                if (q.getId() == p.getId())
                    throw invalid_argument("Duplicate ID " + to_string(p.getId()));
            loaded.push_back(move(p));
        }
        catch (const exception& e) {
            throw runtime_error("Error on line " + to_string(lineNo) + ": " + e.what());
        }
    }
    if (count >= 0 && static_cast<size_t>(count) != loaded.size())
        throw runtime_error("The number of records does not match COUNT (file is corrupted).");

    int maxId = 0;
    for (const auto& p : loaded) maxId = max(maxId, p.getId());
    players_ = move(loaded);
    nextId_ = max(next, maxId + 1);
}

ostream& operator<<(ostream& os, const TransferManager& m) {
    os << "===== TRANSFER MARKET =====\n";
    if (m.players_.empty()) {
        os << "(no players)\n";
    }
    else {
        for (const auto& p : m.players_) os << p << '\n';
    }
    os << "----------------------------\n"
        << "Total players: " << m.players_.size() << " | Total value: " << fixed
        << setprecision(2) << m.getTotalValue() << " EUR\n";
    return os;
}