// Watermark: Living_Sin (intricos777-dot) + AI agents (Hermes, Lia, opencode) - collaborative work
#pragma once
#include <string>
namespace dot {
struct CharacterPreset { std::string presetId; std::string name; std::string playerClass; };
class CharacterCreator {
public:
  bool createFromPreset(const CharacterPreset& preset);
  bool randomize();
};
}
