#include "MarketItem.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <stdexcept>

#include "Util.h"

// ---------------------------------------------------------------------------
//  Enum tables
// ---------------------------------------------------------------------------
const vector<Status>& allStatuses() {
    static const vector<Status> v = { Status::Available, Status::Injured, Status::Suspended,
                                          Status::Resting };
    return v;
}

const vector<Position>& allPositions() {
    static const vector<Position> v = { Goalkeeper, Defender, Midfielder, Forward };
    return v;
}

const vector<Team>& allTeams() {
    static const vector<Team> v = { Levski, CSKA, Ludogorets, Lokomotiv, Sayana };
    return v;
}

bool isValid(Position p) {
    const auto& v = allPositions();
    return find(v.begin(), v.end(), p) != v.end();
}

bool isValid(Team t) {
    const auto& v = allTeams();
    return find(v.begin(), v.end(), t) != v.end();
}

// ---------------------------------------------------------------------------
//  Status
// ---------------------------------------------------------------------------
string statusToToken(Status s) {
    switch (s) {
    case Status::Available: return "AVAILABLE";
    case Status::Injured: return "INJURED";
    case Status::Suspended: return "SUSPENDED";
    case Status::Resting: return "RESTING";
    }
    return "AVAILABLE";
}

Status statusFromToken(const string& token) {
    const string u = util::toUpper(util::trim(token));
    for (Status s : allStatuses())
        if (statusToToken(s) == u) return s;
    throw invalid_argument("Unknown status: '" + token +
        "' (valid: AVAILABLE, INJURED, SUSPENDED, RESTING)");
}

string statusToText(Status s) {
    switch (s) {
    case Status::Available: return "Available";
    case Status::Injured: return "Injured";
    case Status::Suspended: return "Suspended";
    case Status::Resting: return "Resting";
    }
    return "?";
}

// ---------------------------------------------------------------------------
//  Position
// ---------------------------------------------------------------------------
string positionToString(Position p) {
    switch (p) {
    case Goalkeeper: return "Goalkeeper";
    case Defender: return "Defender";
    case Midfielder: return "Midfielder";
    case Forward: return "Forward";
    }
    return "?";
}

Position positionFromString(const string& s) {
    static const struct { Position p; const char* abbr; } abbrs[] = {
        { Goalkeeper, "GK" },{ Defender, "DF" },{ Midfielder, "MF" },{ Forward, "FW" } };
    const string u = util::toUpper(util::trim(s));
    for (const auto& a : abbrs)
        if (u == a.abbr || u == util::toUpper(positionToString(a.p))) return a.p;
    throw invalid_argument("Unknown position: '" + s +
        "' (valid: Goalkeeper/GK, Defender/DF, Midfielder/MF, Forward/FW)");
}

// ---------------------------------------------------------------------------
//  Team
// ---------------------------------------------------------------------------
string teamToString(Team t) {
    switch (t) {
    case Levski: return "Levski";
    case CSKA: return "CSKA";
    case Ludogorets: return "Ludogorets";
    case Lokomotiv: return "Lokomotiv";
    case Sayana: return "Sayana";
    }
    return "?";
}

Team teamFromString(const string& s) {
    const string u = util::toUpper(util::trim(s));
    for (Team t : allTeams())
        if (util::toUpper(teamToString(t)) == u) return t;
    string list;
    for (Team t : allTeams()) list += (list.empty() ? "" : ", ") + teamToString(t);
    throw invalid_argument("Unknown team: '" + s + "' (valid: " + list + ")");
}

// ---------------------------------------------------------------------------
//  MarketItem
// ---------------------------------------------------------------------------
MarketItem::MarketItem() : id_(0), price_(0.0), status_(Status::Available) {}

MarketItem::MarketItem(int id, double price, Status status)
    : id_(0), price_(0.0), status_(status) {
    setId(id);
    setPrice(price);
}

int MarketItem::getId() const { return id_; }
double MarketItem::getPrice() const { return price_; }
Status MarketItem::getStatus() const { return status_; }

void MarketItem::setId(int id) {
    if (id < 0) throw invalid_argument("ID cannot be negative.");
    id_ = id;
}

void MarketItem::setPrice(double price) {
    if (!isfinite(price) || price < 0.0)
        throw invalid_argument("Price must be a non-negative finite number.");
    price_ = price;
}

void MarketItem::setStatus(Status status) { status_ = status; }

void MarketItem::print(ostream& os) const {
    os << "[ID " << id_ << "] " << fixed << setprecision(2) << price_ << " EUR, "
        << statusToText(status_);
}

ostream& operator<<(ostream& os, const MarketItem& item) {
    item.print(os);  // Player prints its own details
    return os;
}