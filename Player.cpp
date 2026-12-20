#include "Player.h"

#include <iomanip>
#include <sstream>
#include <stdexcept>

#include "Util.h"

Player::Player()
    : MarketItem(), name_("Unknown"), position_(Midfielder), age_(18), team_(Levski), goals_(0),
    assists_(0), matches_(0) {
}

Player::Player(const string& name, Position position, int age, Team team, double price, int goals, int assists, int matches, int id,
    Status status)
    : MarketItem(id, price, status), name_("Unknown"), position_(Midfielder), age_(18),
    team_(Levski), goals_(0), assists_(0), matches_(0) {
    setName(name);
    setPosition(position);
    setAge(age);
    setTeam(team);
    setGoals(goals);
    setAssists(assists);
    setMatches(matches);
}

const string& Player::getName() const { return name_; }
Position Player::getPosition() const { return position_; }
int Player::getAge() const { return age_; }
Team Player::getTeam() const { return team_; }
int Player::getGoals() const { return goals_; }
int Player::getAssists() const { return assists_; }
int Player::getMatches() const { return matches_; }

void Player::setName(const string& n) {
    const string t = util::trim(n);
    util::checkText(t, "Името");
    name_ = t;
}

void Player::setPosition(Position p) {
	if (!isValid(p)) throw invalid_argument("Invalid position.");
    position_ = p;
}

void Player::setAge(int a) {
    if (a < 15 || a > 50) throw invalid_argument("Age must be between 15 and 50.");
    age_ = a;
}

void Player::setTeam(Team c) {
    if (!isValid(c)) throw invalid_argument("Invalid team.");
    team_ = c;
}

void Player::setGoals(int g) {
    if (g < 0) throw invalid_argument("Goals cannot be negative.");
    goals_ = g;
}

void Player::setAssists(int a) {
    if (a < 0) throw invalid_argument("Assists cannot be negative.");
    assists_ = a;
}

void Player::setMatches(int m) {
    if (m < 0) throw invalid_argument("Matches cannot be negative.");
    matches_ = m;
}

void Player::print(ostream& os) const {
    os << "[ID " << getId() << "] " << name_ << " | " << positionToString(position_) << " | " << age_
        << " years | " << teamToString(team_) << " | " << fixed << setprecision(2) << getPrice() << " EUR | "
        << statusToText(getStatus()) << " | matches: " << matches_ << ", goals: " << goals_
        << ", assists: " << assists_;
}

string Player::toStateRecord() const {
    ostringstream os;
    os << getId() << '|' << statusToToken(getStatus()) << '|' << fixed << setprecision(2)
        << getPrice() << '|' << name_ << '|' << positionToString(position_) << '|' << age_
        << '|' << teamToString(team_) << '|'
        << goals_ << '|' << assists_ << '|' << matches_;
    return os.str();
}

Player Player::fromStateRecord(const string& line) {
    const auto f = util::split(line, '|');
    if (f.size() != 10)
        throw invalid_argument("Expected 10 fields, found " + to_string(f.size()));
    return Player(f[3], positionFromString(f[4]), util::parseInt(f[5], "age"),
        teamFromString(f[6]), util::parseDouble(f[2], "price"), util::parseInt(f[7], "goals"),
        util::parseInt(f[8], "assists"), util::parseInt(f[9], "matches"),
        util::parseInt(f[0], "ID"), statusFromToken(f[1]));
}

Player Player::fromImportRecord(const string& line) {
    const auto f = util::split(line, '|');
    if (f.size() != 5 && f.size() != 8)
        throw invalid_argument("Expected 5 or 8 fields, found " + to_string(f.size()));
    int g = 0, a = 0, m = 0;
    if (f.size() == 8) {
        g = util::parseInt(f[5], "goals");
        a = util::parseInt(f[6], "assists");
        m = util::parseInt(f[7], "matches");
    }
    return Player(f[0], positionFromString(f[1]), util::parseInt(f[2], "age"),
        teamFromString(f[3]), util::parseDouble(f[4], "price"), g, a, m);
}