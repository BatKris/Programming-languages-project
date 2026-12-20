#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

#include "Player.h"
#include "TransferManager.h"
#include "Util.h"

using namespace std;

namespace ui {

    const std::string STATE_FILE = "market_state.txt";
    const std::string IMPORT_FILE = "players_import.txt";

    std::string teamChoices() {
        std::string s;
        for (Team t : allTeams()) s += (s.empty() ? "" : "/") + teamToString(t);
        return s;
    }

    std::string positionChoices() {
        std::string s;
        for (Position p : allPositions()) s += (s.empty() ? "" : "/") + positionToString(p);
        return s + " or GK/DF/MF/FW";
    }

    std::string statusChoices() {
        std::string s;
        for (Status st : allStatuses()) s += (s.empty() ? "" : "/") + statusToToken(st);
        return s;
    }

    bool readLine(const std::string& prompt, std::string& out) {
        std::cout << prompt;
        if (!std::getline(std::cin, out)) return false;
        out = util::trim(out);
        return true;
    }

    std::string ask(const std::string& prompt) {
        std::string s;
        if (!readLine(prompt, s)) { std::cout << "\nEnd of input.\n"; std::exit(0); }
        return s;
    }

    int askInt(const std::string& prompt) {
        while (true) {
            try { return util::parseInt(ask(prompt), "value"); }
            catch (const std::exception& e) { std::cout << "  ! " << e.what() << "\n"; }
        }
    }

    double askDouble(const std::string& prompt) {
        while (true) {
            try { return util::parseDouble(ask(prompt), "value"); }
            catch (const std::exception& e) { std::cout << "  ! " << e.what() << "\n"; }
        }
    }

    void printList(const std::vector<Player>& v) {
        if (v.empty()) { std::cout << "No players found.\n"; return; }
        for (const auto& p : v) std::cout << p << '\n';
        std::cout << "Found: " << v.size() << "\n";
    }

    void printImport(const ImportResult& r) {
        std::cout << "Imported: " << r.added << ", skipped: " << r.skipped << "\n";
        for (const auto& e : r.errors) std::cout << "  - " << e << "\n";
    }

    void addPlayer(TransferManager& m) {
        try {
            Player p;  // every field is validated by its setter; ask again on error
            auto retry = [](auto fn) {
                while (true) {
                    try { fn(); return; }
                    catch (const std::exception& e) { std::cout << "  ! " << e.what() << "\n"; }
                }
                };
            retry([&] { p.setName(ask("Name: ")); });
            retry([&] { p.setPosition(positionFromString(ask("Position (" + positionChoices() + "): "))); });
            retry([&] { p.setAge(askInt("Age: ")); });
            retry([&] { p.setTeam(teamFromString(ask("Team (" + teamChoices() + "): "))); });
            retry([&] { p.setPrice(askDouble("Price (EUR): ")); });
            retry([&] { p.setMatches(askInt("Matches: ")); });
            retry([&] { p.setGoals(askInt("Goals: ")); });
            retry([&] { p.setAssists(askInt("Assists: ")); });
            int id = m.addPlayer(p);
            std::cout << "Added player with ID " << id << ".\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    void removePlayer(TransferManager& m) {
        try {
            int id = askInt("ID to remove: ");
            m.removePlayer(id);
            std::cout << "Player removed.\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    void search(const TransferManager& m) {
        std::cout << "Search by: 1) name  2) team  3) position  4) price range  5) age range\n";
        try {
            switch (askInt("Choice: ")) {
            case 1: printList(m.searchByName(ask("Name: "))); break;
            case 2: printList(m.searchByTeam(teamFromString(ask("Team (" + teamChoices() + "): ")))); break;
            case 3: printList(m.searchByPosition(positionFromString(ask("Position (" + positionChoices() + "): ")))); break;
            case 4: {
                double lo = askDouble("Min. price: "); double hi = askDouble("Max. price: ");
                printList(m.searchByPriceRange(lo, hi)); break;
            }
            case 5: {
                int lo = askInt("Min. age: "); int hi = askInt("Max. age: ");
                printList(m.searchByAgeRange(lo, hi)); break;
            }
            default: std::cout << "Invalid choice.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    void sortMenu(TransferManager& m) {
        std::cout << "Sort by: 1) ID  2) name  3) price  4) age  5) goals  6) team\n";
        int c = askInt("Choice: ");
        static const SortKey keys[] = { SortKey::Id, SortKey::Name, SortKey::Price,
                                       SortKey::Age, SortKey::Goals, SortKey::Team };
        if (c < 1 || c > 6) { std::cout << "Invalid choice.\n"; return; }
        std::string dir = util::toLower(ask("Order (1 = ascending, 2 = descending): "));
        m.sortBy(keys[c - 1], dir != "2");
        std::cout << "Sorted.\n" << m;
    }

    void editPlayer(TransferManager& m) {
        try {
            Player* p = m.findById(askInt("ID of player to edit: "));
            if (!p) throw std::invalid_argument("Player not found.");
            std::cout << *p << "\n1) change price  2) change status\n";
            int c = askInt("Choice: ");
            if (c == 1) {
                p->setPrice(askDouble("New price: "));
            }
            else if (c == 2) {
                p->setStatus(statusFromToken(ask("Status (" + statusChoices() + "): ")));
            }
            else {
                std::cout << "Invalid choice.\n";
                return;
            }
            std::cout << "Updated: " << *p << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }

    void menu() {
        std::cout << "\n=== TRANSFER MARKET MANAGER ===\n"
            "1. Add player\n2. Remove player\n3. Show all players\n"
            "4. Search\n5. Sort\n6. Edit (price/status)\n"
            "7. Import from file\n8. Save state\n9. Load state\n0. Exit\n";
    }

}  // namespace ui

int main() {
    TransferManager manager;

    // On start-up: load the saved state (if any), then auto-import players.
    try {
        if (std::filesystem::exists(ui::STATE_FILE)) {
            manager.loadFromFile(ui::STATE_FILE);
            std::cout << "Loaded state from '" << ui::STATE_FILE << "' (" << manager.size()
                << " players).\n";
        }
    }
    catch (const std::exception& e) {
        std::cout << "Warning: " << e.what() << "\n";
    }
    try {
        std::cout << "Automatic import from '" << ui::IMPORT_FILE << "'...\n";
        ui::printImport(manager.importFromFile(ui::IMPORT_FILE));
    }
    catch (const std::exception& e) {
        std::cout << "Import skipped: " << e.what() << "\n";
    }

    while (true) {
        ui::menu();
        int choice;
        try { choice = util::parseInt(ui::ask("Choice: "), "choice"); }
        catch (const std::exception& e) { std::cout << "Error: " << e.what() << "\n"; continue; }

        try {
            switch (choice) {
            case 1: ui::addPlayer(manager); break;
            case 2: ui::removePlayer(manager); break;
            case 3: std::cout << manager; break;
            case 4: ui::search(manager); break;
            case 5: ui::sortMenu(manager); break;
            case 6: ui::editPlayer(manager); break;
            case 7: {
                std::string path = ui::ask("File for import [" + ui::IMPORT_FILE + "]: ");
                ui::printImport(manager.importFromFile(path.empty() ? ui::IMPORT_FILE : path));
                break;
            }
            case 8: {
                std::string path = ui::ask("File for saving [" + ui::STATE_FILE + "]: ");
                if (path.empty()) path = ui::STATE_FILE;
                manager.saveToFile(path);
                std::cout << "State saved to '" << path << "'.\n";
                break;
            }
            case 9: {
                std::string path = ui::ask("File for loading [" + ui::STATE_FILE + "]: ");
                if (path.empty()) path = ui::STATE_FILE;
                manager.loadFromFile(path);
                std::cout << "Loaded " << manager.size() << " players.\n";
                break;
            }
            case 0:
                if (util::toLower(ui::ask("Save state before exiting? (y/n): ")) == "y") {
                    manager.saveToFile(ui::STATE_FILE);
                    std::cout << "Saved to '" << ui::STATE_FILE << "'.\n";
                }
                std::cout << "Goodbye!\n";
                return 0;
            default: std::cout << "Invalid choice.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}