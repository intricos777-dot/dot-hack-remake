// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstdint>

#include "character.hpp"
#include "combat_system.hpp"
#include "world_data.hpp"

namespace dhack {

// ---- NPC System ----------------------------------------------------------

using Hour = uint32_t;

struct NPCSchedule {
    std::string location;
    std::map<Hour, std::string> lines;
};

struct NPCDef {
    std::string id;
    std::string name;
    std::string role;      // "player", "guild", "merchant", "quest", "enemy"
    std::string zone;      // home zone in The World
    std::string appearance;
    std::vector<NPCSchedule> schedules;
    std::vector<std::string> general_lines;
};

class NPCDb {
public:
    void register_defaults();
    const std::vector<NPCDef>& npcs() const { return m_npcs; }
    const NPCDef* find(const std::string& id) const;
    std::vector<const NPCDef*> in_zone(const std::string& zone) const;
    std::string get_line(const NPCDef& npc, Hour hour) const;
private:
    std::vector<NPCDef> m_npcs;
};

} // namespace dhack