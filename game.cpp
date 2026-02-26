#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <ctime>

// Structure to hold Player Data for high-speed access
struct PlayerProfile {
    int userId;
    std::string name;
    bool isVip;
    bool inZenArea;
    long bELI;
};

class DeathSquadronEngine {
private:
    // Simulated Global Ban List (Centralized in C++ Memory)
    std::vector<int> globalBanList = {1234567, 8901234};

public:
    // 1. GLOBAL BAN CHECK (Gatekeeper)
    bool isAccessGranted(int userId) {
        for (int bannedId : globalBanList) {
            if (userId == bannedId) return false;
        }
        return true;
    }

    // 2. STACKED REWARD CALCULATOR (The Logic)
    // Formula: Base * Weekend(2x) * VIP(2x) * Zen(2x)
    long calculateTotalPayout(PlayerProfile& player, int baseReward) {
        float multiplier = 1.0f;

        // Check for Weekend (Sat=6, Sun=0)
        time_t now = time(0);
        tm *ltm = localtime(&now);
        if (ltm->tm_wday == 0 || ltm->tm_wday == 6) {
            multiplier *= 2.0f;
        }

        // Apply VIP Bonus
        if (player.isVip) multiplier *= 2.0f;

        // Apply AFK Zen Area Bonus
        if (player.inZenArea) multiplier *= 2.0f;

        return (long)(baseReward * multiplier);
    }
};
int main() {
    DeathSquadronEngine engine;
    
    // Example: A VIP player in the Zen Area kills a Boss
    PlayerProfile player1 = {99999, "Admin_Dev", true, true, 50000};
    int baseBossReward = 5000;

    std::cout << "--- DEATH SQUADRON BOOT SEQUENCE ---" << std::endl;

    // STEP 1: Security Check
    if (engine.isAccessGranted(player1.userId)) {
        std::cout << "[AUTH] Player " << player1.name << " verified." << std::endl;
        
        // STEP 2: Reward Calculation
        long finalPayout = engine.calculateTotalPayout(player1, baseBossReward);
        player1.bELI += finalPayout;
        
        std::cout << "[ECONOMY] Reward Processed: $" << finalPayout << std::endl;
        std::cout << "[DATABASE] New Balance for " << player1.name << ": $" << player1.bELI << std::endl;
    } else {
        std::cout << "[SECURITY] Access Denied: User is on Global Ban List." << std::endl;
    }

    return 0;
}