// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace dhack {

// ---- Combat System --------------------------------------------------------

struct CombatMove {
    std::string name;
    std::string type;  // "attack", "magic", "heal", "buff", "skill"
    uint32_t power = 0;
    uint32_t mp_cost = 0;
};

struct EnemyState {
    std::string name;
    uint32_t hp;
    uint32_t max_hp;
    uint32_t mp;
    uint32_t attack;
    uint32_t defense;
    uint32_t speed;
    std::vector<std::string> skills;
    std::vector<std::string> drops;
    uint32_t exp_reward = 0;
    uint32_t gold_reward = 0;
};

enum class BattlePhase { intro, player_turn, enemy_turn, victory, defeat };

class CombatEngine {
public:
    CombatEngine() = default;

    void engage(const EnemyState& enemy, uint32_t player_hp, uint32_t player_max_hp,
                uint32_t player_mp, uint32_t player_max_mp);

    std::vector<std::string> attack();
    std::vector<std::string> use_skill(const std::string& skill);
    std::vector<std::string> defend();
    std::vector<std::string> use_item(const std::string& item);
    std::vector<std::string> flee();

    bool is_over() const;
    bool player_won() const { return m_phase == BattlePhase::victory; }
    uint32_t enemy_hp() const { return m_enemy_hp; }
    uint32_t player_hp() const { return m_player_hp; }
    uint32_t player_mp() const { return m_player_mp; }
    BattlePhase phase() const { return m_phase; }
    std::vector<std::string> drops_earned() const { return m_drops_earned; }

private:
    BattlePhase m_phase = BattlePhase::intro;
    EnemyState m_enemy;
    uint32_t m_enemy_hp = 0;
    uint32_t m_enemy_max_hp = 0;
    uint32_t m_player_hp = 0;
    uint32_t m_player_max_hp = 0;
    uint32_t m_player_mp = 0;
    uint32_t m_player_max_mp = 0;
    uint32_t m_player_defending = false;
    std::vector<std::string> m_drops_earned;
    std::vector<CombatMove> m_player_moves;

    void enemy_turn();
    void check_victory();
};

} // namespace dhack