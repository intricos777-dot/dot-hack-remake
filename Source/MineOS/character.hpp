// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace dhack {

// ---- Character Progression -----------------------------------------------

struct CharacterState {
    std::string name = "Kite";
    std::string class_name = "Blademaster";
    uint32_t level = 1;
    uint32_t exp = 0;
    uint32_t exp_to_next = 100;
    uint32_t hp = 100;
    uint32_t max_hp = 100;
    uint32_t mp = 50;
    uint32_t max_mp = 50;
    uint32_t attack = 10;
    uint32_t defense = 8;
    uint32_t speed = 12;
    uint32_t gold = 0;
    std::string current_zone = "mac_anu";
    std::vector<std::string> inventory;
    std::vector<std::string> skills = {"Slash", "Thunder", "Cure"};
    std::vector<std::string> quest_log;
};

class CharacterManager {
public:
    CharacterManager() = default;

    CharacterState& state() { return m_state; }
    const CharacterState& state() const { return m_state; }

    bool gain_exp(uint32_t amount);
    void level_up();
    bool learn_skill(const std::string& skill);
    void add_item(const std::string& item);
    void remove_item(const std::string& item);
    void restore_hp(uint32_t amount);
    void restore_mp(uint32_t amount);

private:
    CharacterState m_state;
};

} // namespace dhack