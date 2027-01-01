// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
#include <vector>
#include <cstdint>

namespace dhack {

// ---- World System --------------------------------------------------------

struct WorldZone {
    std::string id;
    std::string name;
    std::string server_id;
    std::string description;
    std::vector<std::string> npcs;
    std::vector<std::string> monsters;
    uint32_t level_min = 1;
    uint32_t level_max = 10;
    uint32_t seed = 0;
};

struct WorldItem {
    std::string id;
    std::string name;
    std::string type;  // "weapon", "armor", "skill", "key", "consumable"
    std::string description;
    uint32_t value = 0;
    uint32_t level = 1;
};

class WorldData {
public:
    WorldData() = default;

    void register_defaults();
    const std::vector<WorldZone>& zones() const { return m_zones; }
    const std::vector<WorldItem>& items() const { return m_items; }
    const WorldZone* find_zone(const std::string& id) const;
    const WorldItem* find_item(const std::string& id) const;
private:
    std::vector<WorldZone> m_zones;
    std::vector<WorldItem> m_items;
};

} // namespace dhack